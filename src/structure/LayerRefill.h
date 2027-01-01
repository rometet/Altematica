#pragma once
#include "structure/MaterialGrabRules.h"
#include "structure/MaterialObservation.h"
#include "structure/LayerDisplayTypes.h"
#include <set>

namespace lholo::structure::detail {
// All outstanding cells already visible in cumulative mode share one
// mandatory budget. Only subsequent layers may be added one at a time.
constexpr int refillLayer(int layer,int current,LayerDisplayMode mode) {
    if (!supportsLayerRefill(mode) || layer<0) return -1;
    if (layer>=current) return layer;
    return mode==LayerDisplayMode::UpToCurrent ? current : -1;
}
using LayerNeeds = std::map<int,std::map<std::size_t,MaterialUnits>>;
struct RefillSpace {
    int empty{};
    std::map<std::string,int> merge;
    bool operator==(RefillSpace const&) const = default;
};
struct RefillPlan {
    int last{}, slots{};
    bool partial{};
    std::vector<MaterialRequirement> rows;
};

// A target is an absolute carried quantity. Every container interaction
// subtracts live inventory again, including moves from previous chests.
inline RefillPlan planLayerRefill(LayerNeeds const& layers, std::vector<MaterialRequirement> const& palette,
    std::set<std::string> const& ignored, int first, std::optional<int> fixedLast,
    std::map<std::string,int> const& inventory, RefillSpace const& space) {
    struct Demand { std::size_t index{}; std::uint64_t total{}; int stack{}; };
    std::map<std::string,Demand> totals;
    auto count=[](auto const& values,std::string const& id)->std::uint64_t {
        auto it=values.find(id);
        return it==values.end()?0:std::max(0,it->second);
    };
    RefillPlan plan{first};
    bool shortage=false;
    for(auto it=layers.lower_bound(first);it!=layers.end();++it) {
        auto const& [layer,needs]=*it;
        if (fixedLast && layer>*fixedLast) break;
        if (!fixedLast && layer>first && !shortage) break;
        auto candidate=totals;
        bool unknown=false, added=false;
        for(auto const& [i,units]:needs) {
            auto const& row=palette[i];
            if(!row.autoGrab || row.sourceCells || row.itemId.empty() || ignored.contains(row.key)) continue;
            unknown |= units.unknown!=0;
            if (!units.confirmedRemaining()) continue;
            auto& demand=candidate[row.itemId];
            demand.index=i;
            int size=std::clamp(row.stackSize,1,255);
            demand.stack=demand.stack?std::min(demand.stack,size):size;
            demand.total=materialSum(demand.total,units.confirmedRemaining());
            added=true;
        }
        if(unknown && layer>first) break;
        if(!added) { if(unknown) break; continue; }
        std::uint64_t slots=0;
        bool missing=false;
        for(auto const& [id,d]:candidate) {
            auto have=count(inventory,id);
            missing |= d.total>have;
            auto covered=have+count(space.merge,id);
            if(d.total>covered) slots+=1+(d.total-covered-1)/d.stack;
        }
        if(slots>static_cast<unsigned>(space.empty) && layer>first) break;
        plan.last=layer;
        plan.slots=static_cast<int>(std::min<std::uint64_t>(slots,2147483647));
        plan.partial=plan.slots>space.empty;
        totals=std::move(candidate);
        shortage=missing;
        if(plan.partial || unknown) break;
    }
    if(!shortage) return {};
    int free=space.empty;
    for(auto const& [id,d]:totals) {
        auto have=count(inventory,id);
        if(d.total<=have) continue;
        auto row=palette[d.index];
        row.placed=row.unknown=0;
        row.progressKnown=true;
        row.count=d.total;
        if (plan.partial) {
            auto covered=have+count(space.merge,id);
            row.count=std::min(row.count,covered+static_cast<std::uint64_t>(free)*d.stack);
            if(row.count>covered) free-=static_cast<int>(1+(row.count-covered-1)/d.stack);
        }
        if (row.count>have) plan.rows.push_back(std::move(row));
    }
    return plan;
}
} // namespace lholo::structure::detail
