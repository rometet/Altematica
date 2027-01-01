// LHolo - shared material ledger. Native registry access stays on the game
// thread; the worker consumes immutable palette metadata and correction deltas.
#include "structure/MaterialTracker.h"
#include "structure/MaterialGrabRules.h"
#include "structure/LayerRefill.h"
#include "place/PlacementFeedback.h"
#include "place/HotbarPolicy.h"
#include "structure/InventoryContents.h"
#include "structure/NativeMaterialQuantity.h"
#include "structure/MaterialObservation.h"
#include "structure/StructureLoader.h"
#include "structure/StructureSession.h"
#include "structure/StructureUiState.h"
#include "structure/PlacementTransform.h"
#include "structure/SchematicRuntime.h"
#include "structure/ClientOnlyGrab.h"
#include "projection/Projection.h"
#include "app/FutureResult.h"
#include "app/NativeCallbackBoundary.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/world/item/ItemStack.h"
#include <Windows.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <future>
#include <map>
#include <unordered_map>
#include <utility>
#include <stdexcept>

namespace lholo::structure::detail {
namespace {
using Key=projection::MaterialProgressKey;
using Input=projection::MaterialProgressSnapshot;
constexpr std::uint64_t interval=400;
std::atomic_bool invalidated{}, inventoryRequested{};
struct Definition {
    std::size_t bucket{};
    unsigned quantity{};
    std::array<int,3> partner{};
    bool paired{}, secondary{};
    std::string family;
};
struct Palette {
    std::shared_ptr<LoadedStructure const> source;
    std::unordered_map<Block const*,Definition> definitions,liquidDefinitions;
    std::vector<MaterialRequirement> rows;
};
struct ScopeCounts {
    std::vector<MaterialUnits> rows;
};
struct Ledger {
    Key key{};
    bool live{};
    std::shared_ptr<Palette const> palette;
    ScopeCounts whole,visible;
    bool refill{};
    std::vector<std::size_t> excluded;
    LayerNeeds layers;
    std::vector<std::uint8_t> observations;
    // Only multi-cell objects need an explicit relationship.
    std::unordered_map<std::size_t,std::size_t> partners;
};
struct Worker {
    std::optional<std::future<Ledger>> pending;
    std::optional<Ledger> baseline;
    std::shared_ptr<Palette const> palette;
    InventoryItemCounts inventory;
    RefillSpace space;
    bool refill{};
    std::vector<std::size_t> excluded;
    bool inventoryComplete{};
    std::uint64_t nextScan{},nextInventory{},publishedToken{},publishedHudRevision{};
    bool dirty{true}, requested{};
    std::optional<Key> publishedKey;
};
Worker& worker(){static Worker value;return value;}
bool sameScope(Key const& a,Key const& b) {
    auto copy=a;copy.progressRevision=b.progressRevision;return copy==b;
}
Definition const* definition(Palette const& p,Block const* b,bool liquid=false) {
    auto const& definitions=liquid?p.liquidDefinitions:p.definitions;
    auto it=definitions.find(b);return it==definitions.end()?nullptr:&it->second;
}
std::shared_ptr<Palette const> makePalette(std::shared_ptr<LoadedStructure const> const& loaded) {
    auto p=std::make_shared<Palette>();p->source=loaded;
    std::map<std::string,std::size_t> identities;
    auto add=[&](Block const* b,bool liquid){
        auto& definitions=liquid?p->liquidDefinitions:p->definitions;
        if(!b || definitions.contains(b))return;
        Definition def{};
        auto const name=b->getTypeName();
        auto const q=nativeMaterialQuantity(*b);
        // rc.6 groups block states by material name, and looks up inventory
        // by the collectible ID from the neutral block-to-item resolver.
        auto const key=block::materialKey(name);
        if(!q || key.empty()){definitions.emplace(b,def);return;}
        MaterialRequirement row;
        row.typeName=block::slabItemName(name);
        if(materialFluid(name)){
            row.nameKey=(name=="minecraft:water" || name=="minecraft:flowing_water")?i18n::TextKey::MaterialWater:i18n::TextKey::MaterialLava;
            row.autoGrab=false;row.sourceCells=true;
        }else if(auto const item=block::resolvePlacementItem(*b);item.valid){
            row.itemId=item.itemId;
            row.displayName=item.displayName;
            row.stackSize=item.stackSize;
        }else{
            row.displayName=b->getDisplayName();
            row.autoGrab=false;
        }
        if(row.displayName.empty())row.displayName=row.typeName;
        auto const group=std::string{liquid?"liquid:":"body:"}+key;
        row.key=group+"|item="+row.itemId;
        auto [it,inserted]=identities.try_emplace(group,p->rows.size());
        if(inserted)p->rows.push_back(row);
        else p->rows[it->second].autoGrab &= row.autoGrab;
        def.bucket=it->second;def.quantity=q;
        if(auto upper=block::serializedBoolState(*b,"upper_block_bit")){
            def.paired=true;def.secondary=*upper;def.partner={0,*upper?-1:1,0};
        } else if(auto head=block::serializedBoolState(*b,"head_piece_bit")){
            int d=nativeMaterialDirection(*b);
            if(d>=0 && d<4){
                constexpr int x[]{0,-1,0,1},z[]{1,0,-1,0};
                int sign=*head?-1:1;def.paired=true;def.secondary=*head;def.partner={x[d]*sign,0,z[d]*sign};
            }
        }
        if(def.paired)def.family=name;
        definitions.emplace(b,def);
    };
    loaded->renderBlocks.forEachStoredValue([&](auto const& cell){add(cell.block,false);add(cell.liquid,true);});
    return p;
}
bool visibleCell(Ledger const& l,StructureBlock const& entry){
    if(!l.live)return true;
    auto const& s=*l.palette->source;
    auto layer=layerOf({{s.sizeX,s.sizeY,s.sizeZ},{},l.key.rotation,l.key.mirror},
        {entry.x,entry.y,entry.z},l.key.layerAxis);
    return projection::isLayerVisible(layer,l.key.layerDisplayMode,l.key.displayLayer,
        entry.materialIndex,entry.liquidMaterialIndex,l.key.layerAxis);
}
int sourceLayer(Ledger const& l,StructureBlock const& e) {
    auto const& s=*l.palette->source;
    return layerOf({{s.sizeX,s.sizeY,s.sizeZ},{},l.key.rotation,l.key.mirror},
        {e.x,e.y,e.z},l.key.layerAxis);
}
void accumulate(Ledger& l,std::size_t index,bool add,bool body=true,bool liquid=true){
    auto const& cells=l.palette->source->renderBlocks;
    auto entry=cells[index];
    auto apply=[&](Definition const* d,MaterialUnits value,bool visible,std::optional<std::size_t> peer={}){
        if(!d || !d->quantity)return;
        auto update=[&](ScopeCounts& counts){
            auto& row=counts.rows[d->bucket];
            if(add)addUnits(row,value);
            else if(!subtractUnits(row,value))throw std::runtime_error("material ledger delta mismatch");
        };
        update(l.whole);if(visible)update(l.visible);
        if (!l.refill || !value.remaining() || !l.palette->rows[d->bucket].autoGrab) return;
        auto excluded=[&](std::size_t i){return std::binary_search(l.excluded.begin(),l.excluded.end(),i);};
        auto bucket=[&](StructureBlock const& cell) {
            return refillLayer(sourceLayer(l,cell),l.key.displayLayer,l.key.layerDisplayMode);
        };
        int layer=excluded(index)?-1:bucket(entry);
        if (peer && !excluded(*peer)) {
            auto const other=bucket(cells[*peer]);
            if (other>=0 && (layer<0 || other<layer)) layer=other;
        }
        if (layer<0) return;
        auto& needs=l.layers[layer];
        auto& units=needs[d->bucket];
        if (add) addUnits(units,value);
        else {
            if (!subtractUnits(units,value)) throw std::runtime_error("refill delta mismatch");
            if (!units.total) needs.erase(d->bucket);
            if (needs.empty()) l.layers.erase(layer);
        }
    };
    if(body)if(auto d=definition(*l.palette,entry.block);d && d->quantity){
        auto it=l.partners.find(index);
        if(it==l.partners.end())apply(d,observedUnits(d->quantity,l.observations[index],false),visibleCell(l,entry));
        else {
            auto peer=it->second;
            if(index==materialPairOwner(index,peer,d->secondary))apply(d,pairedUnits(l.observations[index],l.observations[peer]),
                visibleCell(l,entry)||visibleCell(l,cells[peer]),peer);
        }
    }
    if(liquid)if(auto d=definition(*l.palette,entry.liquid,true);d && d->quantity)
        apply(d,observedUnits(d->quantity,l.observations[index],true),visibleCell(l,entry));
}
Ledger buildLedger(std::shared_ptr<Palette const> palette, std::optional<Input> input, std::optional<Ledger> old,
    bool refill,std::vector<std::size_t> excluded) {
    if(input && input->incremental && old && old->palette==palette && sameScope(old->key,input->key)) {
        auto l=std::move(*old);
        auto const& cells=palette->source->renderBlocks;
        for(auto const& change:input->changes){
            if(change.index>=cells.size() || l.observations[change.index]!=change.before)
                throw std::runtime_error("material observation history mismatch");
            auto pair=l.partners.find(change.index);
            auto owner=change.index;
            if(pair!=l.partners.end()){
                auto const* def=definition(*l.palette,cells[change.index].block);
                owner=materialPairOwner(change.index,pair->second,def->secondary);
            }
            accumulate(l,owner,false,true,false);
            accumulate(l,change.index,false,false,true);
            l.observations[change.index]=change.after;
            accumulate(l,owner,true,true,false);
            accumulate(l,change.index,true,false,true);
        }
        l.key=input->key;return l;
    }
    Ledger l;l.palette=std::move(palette);l.live=input.has_value();
    if(input)l.key=input->key;
    l.refill=refill && l.live;
    l.excluded=std::move(excluded);
    auto const& cells=l.palette->source->renderBlocks;
    l.observations=input?std::move(input->materialTypePresent):std::vector<std::uint8_t>(cells.size(),0);
    if(l.observations.size()!=cells.size())throw std::runtime_error("material observation size mismatch");
    l.whole.rows.resize(l.palette->rows.size());l.visible.rows.resize(l.palette->rows.size());
    for(std::size_t i=0;i<cells.size();++i){
        auto e=cells[i];auto d=definition(*l.palette,e.block);
        if(!d || !d->quantity || !d->paired || l.partners.contains(i))continue;
        auto peer=cells.find(e.x+d->partner[0],e.y+d->partner[1],e.z+d->partner[2]);
        if(!peer || *peer==i || l.partners.contains(*peer))continue;
        auto other=definition(*l.palette,cells[*peer].block);
        if(!other || !other->paired || !other->quantity)continue;
        if(materialPairMatches(d->family,other->family,d->partner,other->partner,
            d->secondary,other->secondary,d->bucket,other->bucket)){
            l.partners.emplace(i,*peer);l.partners.emplace(*peer,i);
        }
    }
    for(std::size_t i=0;i<cells.size();++i)accumulate(l,i,true);
    return l;
}
MaterialListSnapshot makeView(Ledger const& l,ScopeCounts const& counts,Worker const& w,
    std::uint64_t token,std::string const& source,bool visible){
    MaterialListSnapshot view;view.scope={l.palette->source->generation,token};view.source=source;
    view.liveProgress=l.live;view.visibleScope=visible;
    for(std::size_t i=0;i<counts.rows.size();++i){
        auto const& c=counts.rows[i];if(!c.total)continue;
        auto row=l.palette->rows[i];row.count=c.total;row.placed=c.placed;row.unknown=c.unknown;row.progressKnown=true;
        view.requirements.push_back(std::move(row));
    }
    std::sort(view.requirements.begin(),view.requirements.end(),[](auto const& a,auto const& b){
        return a.count!=b.count?a.count>b.count:a.key<b.key;
    });
    for(auto const& row:view.requirements){
        view.available.push_back(availableMaterialCount(row,w.inventory,w.inventoryComplete));
    }
    return view;
}
RefillSpace readRefillSpace(LocalPlayer& player) {
    RefillSpace space;
    auto& inventory=player.getInventory();
    for(int i=0;i<std::clamp(inventory.getContainerSize(),0,36);++i) {
        if (place::fast::locked(i)) continue;
        auto const& held=inventory.getItem(i);
        if (held.isNull()) { ++space.empty; continue; }
        if (held.mUserData || !held.mCanPlaceOn.empty() || !held.mCanDestroy.empty()
            || held.getAuxValue()!=0 || held.mCount<=0) continue;
        auto const room=static_cast<int>(held.getMaxStackSize())-static_cast<int>(held.mCount);
        if (room>0) space.merge[held.getTypeName()]+=room;
    }
    return space;
}
std::shared_ptr<MaterialHudSnapshot> refillView(Worker const& w,StructureUiState& ui,Ledger const& l) {
    auto hud=std::make_shared<MaterialHudSnapshot>();
    auto previous=ui.materialHudView();
    std::optional<int> limit;
    // Do not extend a shopping trip when an item is picked up or a slot opens.
    // A full inventory with no possible move is not a trip yet. Recompute
    // the entire range when the player makes room before the first pickup.
    if (previous && previous->refill && !previous->requirements.empty()
        && sameScope(previous->refill->key,l.key))
        limit=previous->refill->last;
    auto const first=l.key.displayLayer;
    if (!w.inventoryComplete || !l.layers.contains(first)) return hud;
    auto list=ui.materialListView();
    static std::set<std::string> const empty;
    auto const& ignored=list && list->scope.generation==l.key.structureGeneration ? list->ignored : empty;
    auto plan=planLayerRefill(l.layers,l.palette->rows,ignored,first,limit,w.inventory,w.space);
    if (plan.rows.empty() && !plan.partial) return hud;
    hud->refill=MaterialHudSnapshot::Refill{l.key,plan.last,plan.slots,w.space.empty,plan.partial};
    hud->requirements=std::move(plan.rows);
    for(auto const& row:hud->requirements)
        hud->available.push_back(availableMaterialCount(row,w.inventory,true).value_or(0));
    return hud;
}
void publish(Worker& w,StructureUiState& ui,bool ready){
    if(!w.baseline)return;
    auto const session=StructureSession::getInstance().snapshot();
    auto const& l=*w.baseline;
    if(session.loaded!=l.palette->source)return;
    auto token=ui.materialListToken(),hudRev=ui.materialHudRevision();
    auto whole=makeView(l,l.whole,w,token,session.lastPath,false);
    auto visible=makeView(l,l.visible,w,token,session.lastPath,true);
    if(!ready && l.live){
        // A moved or suspended projection may not expose its old observations.
        visible=whole;visible.visibleScope=true;
        for(auto* view:{&whole,&visible}){
            view->liveProgress=false;
            for(auto& row:view->requirements){row.placed=0;row.unknown=row.count;}
        }
    }
    if(!ready){
        visible.requirements.clear();visible.available.clear();visible.liveProgress=false;
    }
    if(StructureSession::getInstance().loaded()!=session.loaded)return;
    auto refill=ready && l.refill ? refillView(w,ui,l) : nullptr;
    if(ui.publishMaterialLedger(std::move(whole),std::move(visible),token,hudRev,ready,w.inventoryComplete,std::move(refill))){
        w.publishedToken=token;w.publishedHudRevision=hudRev+1;w.dirty=false;
        w.publishedKey=ready?std::optional<Key>{l.key}:std::nullopt;
    }
}
}
bool currentGrabPlan(MaterialHudSnapshot const& armed, MaterialHudSnapshot const& current) {
    if (!current.ready || !current.availabilityComplete) return false;
    if (!armed.refill || !current.refill) return !armed.refill && !current.refill;
    auto const& key=current.refill->key;
    if (!sameScope(armed.refill->key,key) || current.refill->last>armed.refill->last
        || !place::fast::layerRefill || !place::fast::autoLayer || !clientOnlyGrabEnabled()) return false;
    auto& session=StructureSession::getInstance();
    auto const loaded=session.loaded();
    auto const t=session.transform();
    return loaded && loaded->generation==key.structureGeneration && t.visible
        && t.layerDisplayMode==key.layerDisplayMode && supportsLayerRefill(t.layerDisplayMode)
        && t.layerAxis==key.layerAxis
        && t.displayLayer==key.displayLayer && t.rotation==key.rotation && t.mirror==key.mirror
        && t.offsetX==key.offsetX && t.offsetY==key.offsetY && t.offsetZ==key.offsetZ;
}
void requestMaterialListRefresh(){StructureUiState::getInstance().requestMaterialList();}
void requestMaterialHudAvailabilityRefresh(){
    inventoryRequested.store(true,std::memory_order_release);
    StructureUiState::getInstance().requestMaterialAvailabilityRefresh();
}
void invalidateMaterialList(){
    StructureUiState::getInstance().clearMaterials();
    invalidated.store(true,std::memory_order_release);
}
void tickMaterialTracker(LocalPlayer& player){
    auto& w=worker();auto& ui=StructureUiState::getInstance();
    auto const loaded=StructureSession::getInstance().loaded();
    bool reset=invalidated.exchange(false,std::memory_order_acq_rel);
    if(reset || (w.palette && w.palette->source!=loaded)){
        w.palette.reset();w.baseline.reset();w.publishedKey.reset();w.requested=false;w.dirty=true;w.nextScan=0;w.nextInventory=0;
    }
    if(w.pending && w.pending->wait_for(std::chrono::milliseconds{0})==std::future_status::ready){
        try{
            auto result=app::takeFutureResult(w.pending);
            if(w.palette && result.palette==w.palette){w.baseline=std::move(result);w.dirty=true;}
        }catch(...){w.baseline.reset();w.dirty=true;w.nextScan=0;}
    }
    if(!loaded)return;
    bool const requested=ui.consumeMaterialListRequest();
    w.requested |= requested;
    bool const active=requested || (w.requested && !ui.materialListReady()) || ui.guiVisible() || ui.materialHudEnabled() || clientOnlyGrabEnabled();
    if(!active && !w.refill)return;
    if(!w.palette)w.palette=makePalette(loaded);
    auto key=projection::getMaterialProgressKey();
    if(key && key->structureGeneration!=loaded->generation)key.reset();
    auto now=GetTickCount64();
    bool force=inventoryRequested.exchange(false,std::memory_order_acq_rel)|ui.consumeMaterialAvailabilityRefresh();
    bool const refill=key && supportsLayerRefill(key->layerDisplayMode)
        && key->layerAxis!=LayerAxis::Material && place::fast::layerRefill && place::fast::autoLayer
        && clientOnlyGrabEnabled() && StructureSession::getInstance().transform().visible;
    if (refill!=w.refill) {
        w.refill=refill; w.dirty=true; force=true; w.nextScan=0;
        // A pending delta may own the baseline. Retire its old grab target
        // immediately even if the user disabled the last active HUD feature.
        ui.retireMaterialLedgerProgress();
        w.publishedKey.reset();
    }
    if(force || now>=w.nextInventory){
        if(refill) {
            auto space=readRefillSpace(player);
            w.dirty |= space!=w.space;
            w.space=std::move(space);
            auto ignored=schematic::layerExceptions(loaded->generation,false).indices;
            std::sort(ignored.begin(),ignored.end());
            w.excluded=std::move(ignored);
        } else w.excluded.clear();
        bool complete{};auto inventory=countInventoryItems(player,&complete);
        w.dirty |= inventory!=w.inventory || complete!=w.inventoryComplete;
        w.inventory=std::move(inventory);w.inventoryComplete=complete;w.nextInventory=now+interval;
    }
    if(w.baseline && (w.baseline->refill!=w.refill || w.baseline->excluded!=w.excluded)) {
        w.baseline.reset(); w.publishedKey.reset(); w.dirty=true; w.nextScan=0;
        if (ui.materialHudView()) ui.retireMaterialLedgerProgress();
    }
    // Reject old layer/origin immediately even while a delta worker owns the baseline.
    if(w.publishedKey && (!key || !sameScope(*w.publishedKey,*key))){
        ui.retireMaterialLedgerProgress();
        w.publishedKey.reset();w.dirty=true;
    }
    auto const currentView=ui.materialListView();
    bool ready=w.baseline && w.baseline->live && key && sameScope(w.baseline->key,*key);
    // Don't open a new trip using a consumed stack and pre-placement counts.
    bool const awaitingProgress=ready && w.refill && w.baseline->key.progressRevision!=key->progressRevision;
    // Avoid presenting an obsolete transform while a fresh baseline is in flight.
    if(currentView && currentView->liveProgress && !ready && !w.pending){
        w.dirty=true;
    }
    if(w.baseline && !awaitingProgress && (w.dirty || requested || force || w.publishedToken!=ui.materialListToken() ||
        w.publishedHudRevision!=ui.materialHudRevision()))publish(w,ui,ready);
    if(!w.pending && now>=w.nextScan){
        bool need=!w.baseline || (key && (!w.baseline->live || w.baseline->key!=*key));
        if(need){
            std::optional<Input> input;
            if(key){
                auto prev=w.baseline && w.baseline->live ? std::optional<Key>{w.baseline->key}:std::nullopt;
                input=projection::captureMaterialProgress(*key,prev);
                if(!input){w.nextScan=now+50;return;}
            }
            auto old=input && input->incremental?std::move(w.baseline):std::optional<Ledger>{};
            if(old)w.baseline.reset();
            auto palette=w.palette;
            w.pending.emplace(std::async(std::launch::async,[palette,input=std::move(input),old=std::move(old),refill,excluded=w.excluded]() mutable{
                return buildLedger(std::move(palette),std::move(input),std::move(old),refill,std::move(excluded));
            }));
            w.nextScan=now+interval;
        }
    }
}
void shutdownMaterialTracker(){
    schematic::shutdown();
    auto& w=worker();
    if(w.pending){
        auto inFlight=app::takePendingValue(w.pending);
        app::invokeNativeCallback([&]{(void)inFlight.get();},[](char const* reason) noexcept{
            app::reportNativeCallbackFailure("material ledger shutdown",reason);
        });
    }
    w=Worker{};
    invalidated.store(false,std::memory_order_release);inventoryRequested.store(false,std::memory_order_release);
    StructureUiState::getInstance().clearMaterials();
}
} // namespace lholo::structure::detail
