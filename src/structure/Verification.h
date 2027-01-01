#pragma once

#include "structure/PlacementTransform.h"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace lholo::structure {
enum class VerificationState : std::uint8_t { Ignored, Unknown, Correct, Missing, WrongType, WrongState, Extra };
inline bool placeholderBlock(std::string_view name) {
    return name=="minecraft:unknown" || name=="minecraft:info_update" || name=="minecraft:info_update2";
}
inline VerificationState combineExpectedStates(VerificationState a,VerificationState b) {
    for(auto state:{VerificationState::Unknown,VerificationState::Missing,VerificationState::WrongType,VerificationState::WrongState})
        if(a==state || b==state)return state;
    return a==VerificationState::Ignored?b:a;
}
inline VerificationState classifyCell(bool covered, bool ready, bool expectedAir,
    bool actualAir, bool sameType, bool sameState, bool countExtras) {
    if (!covered) return VerificationState::Ignored;
    if (!ready) return VerificationState::Unknown;
    if (expectedAir) return actualAir ? VerificationState::Correct
        : countExtras ? VerificationState::Extra : VerificationState::Ignored;
    if (actualAir) return VerificationState::Missing;
    if (!sameType) return VerificationState::WrongType;
    return sameState ? VerificationState::Correct : VerificationState::WrongState;
}
struct VerificationTally {
    std::uint64_t correct{}, missing{}, wrongType{}, wrongState{}, extra{}, unknown{}, unknownAir{};
    std::uint64_t total() const { return correct + missing + wrongType + wrongState + unknown; }
    bool removeMismatch(VerificationState state) {
        auto* count=state==VerificationState::Missing ? &missing
            : state==VerificationState::WrongType ? &wrongType
            : state==VerificationState::WrongState ? &wrongState
            : state==VerificationState::Extra ? &extra : nullptr;
        if (!count || !*count) return false;
        --*count;
        return true;
    }
    void add(VerificationState state, bool expectsBlock) {
        switch (state) {
        case VerificationState::Correct: if (expectsBlock) ++correct; break;
        case VerificationState::Unknown: if (expectsBlock) ++unknown; else ++unknownAir; break;
        case VerificationState::Missing: ++missing; break;
        case VerificationState::WrongType: ++wrongType; break;
        case VerificationState::WrongState: ++wrongState; break;
        case VerificationState::Extra: ++extra; break;
        default: break;
        }
    }
};
// Preserve the existing filter values; separate categories are additive.
enum class MistakeFilter : int { Mistakes, WrongAndExtra, WrongState, Missing, WrongType, Extra };
inline bool validMistakeFilter(MistakeFilter filter) {
    return static_cast<int>(filter)>=0 && static_cast<int>(filter)<=static_cast<int>(MistakeFilter::Extra);
}
inline bool matchesFilter(VerificationState state, MistakeFilter filter) {
    switch (filter) {
    case MistakeFilter::WrongAndExtra: return state == VerificationState::WrongType || state == VerificationState::Extra;
    case MistakeFilter::WrongState: return state == VerificationState::WrongState;
    case MistakeFilter::Missing: return state == VerificationState::Missing;
    case MistakeFilter::WrongType: return state == VerificationState::WrongType;
    case MistakeFilter::Extra: return state == VerificationState::Extra;
    case MistakeFilter::Mistakes: return state == VerificationState::Missing || state == VerificationState::WrongType
        || state == VerificationState::WrongState || state == VerificationState::Extra;
    default: return false;
    }
}
inline char const* verificationStateName(VerificationState state) {
    constexpr std::array names{"Ignored", "Unknown", "Correct", "Missing", "WrongType", "WrongState", "Extra"};
    return names[static_cast<std::size_t>(state)];
}
struct Mismatch {
    VerificationState kind{};
    Cell world;
    std::string expected, actual;
    double distanceSquared{};
    // Preserve the native layer which produced this actual-state snapshot.
    // Bubble columns use the extra layer rather than the ordinary liquid one.
    bool actualLiquid{}, actualExtra{};
};
inline bool nearerMismatch(Mismatch const& a, Mismatch const& b) {
    if (a.distanceSquared != b.distanceSquared) return a.distanceSquared < b.distanceSquared;
    if (a.world.x != b.world.x) return a.world.x < b.world.x;
    if (a.world.y != b.world.y) return a.world.y < b.world.y;
    if (a.world.z != b.world.z) return a.world.z < b.world.z;
    return a.kind < b.kind;
}
inline bool retainNearest(std::vector<Mismatch>& heap,Mismatch row,std::size_t cap) {
    if(!cap)return true;
    if(heap.size()<cap){heap.push_back(std::move(row));std::push_heap(heap.begin(),heap.end(),nearerMismatch);return false;}
    if(nearerMismatch(row,heap.front())){
        std::pop_heap(heap.begin(),heap.end(),nearerMismatch);heap.back()=std::move(row);std::push_heap(heap.begin(),heap.end(),nearerMismatch);
    }
    return true;
}
// Clip in source coordinates before traversing air. layerOf is affine with
// slope +1 or -1 on exactly one source axis, including rotated/mirrored views.
template<class Box>
bool clipVerificationRegion(Box& b, PlacementTransform const& transform, LayerAxis axis,
                            LayerDisplayMode mode, int layer) {
    if (b.sizeX<=0 || b.sizeY<=0 || b.sizeZ<=0) return false;
    if (mode==LayerDisplayMode::All) return true;
    if (axis==LayerAxis::Material) return false;
    Cell start{b.x,b.y,b.z};
    auto const base=layerOf(transform,start,axis);
    auto clip=[&](Cell next,int& origin,int& length) {
        auto const slope=layerOf(transform,next,axis)-base;
        if (!slope) return true;
        auto const at=(static_cast<std::int64_t>(layer)-base)*slope;
        bool const lower=mode==LayerDisplayMode::FromCurrent;
        auto const lo=mode==LayerDisplayMode::Single || lower==(slope>0) ? (std::max)(at,std::int64_t{}) : 0;
        auto const hi=mode==LayerDisplayMode::Single || lower!=(slope>0)
            ? (std::min)(at+1,static_cast<std::int64_t>(length)) : length;
        if (lo>=hi) return false;
        origin+=static_cast<int>(lo);
        length=static_cast<int>(hi-lo);
        return true;
    };
    return clip({start.x+1,start.y,start.z},b.x,b.sizeX)
        && clip({start.x,start.y+1,start.z},b.y,b.sizeY)
        && clip({start.x,start.y,start.z+1},b.z,b.sizeZ);
}

// Unique source-region cells, including air. Every region step, emitted cell
// and overlap comparison consumes budget, so even thousands of overlapping
// litematic regions cannot monopolize a tick. Gaps never become expected air.
struct RegionScanCursor {
    std::size_t region{}, prior{};
    std::uint64_t index{};
    std::optional<Cell> candidate;
    template<class Regions>
    std::optional<Cell> next(Regions const& regions,std::size_t& budget) {
        while(budget && region<regions.size()) {
            --budget;
            if(candidate) {
                if(prior<region){
                    auto const& b=regions[prior++];auto const p=*candidate;
                    if(p.x>=b.x && p.y>=b.y && p.z>=b.z && p.x<static_cast<std::int64_t>(b.x)+b.sizeX
                        && p.y<static_cast<std::int64_t>(b.y)+b.sizeY && p.z<static_cast<std::int64_t>(b.z)+b.sizeZ)candidate.reset();
                    continue;
                }
                auto p=candidate;candidate.reset();return p;
            }
            auto const& b=regions[region];
            if(b.sizeX<=0 || b.sizeY<=0 || b.sizeZ<=0){++region;index=0;continue;}
            auto const yz=static_cast<std::uint64_t>(b.sizeY)*b.sizeZ;
            auto const volume=static_cast<std::uint64_t>(b.sizeX)*yz;
            if(index>=volume){++region;index=0;continue;}
            auto const n=index++;candidate=Cell{b.x+static_cast<std::int64_t>(n/yz),b.y+static_cast<std::int64_t>((n%yz)/b.sizeZ),b.z+static_cast<std::int64_t>(n%b.sizeZ)};prior=0;
        }
        return std::nullopt;
    }
};
// A bounded, deterministic cycle over an already ordered result. No world
// scanning occurs in the action/UI; the game-tick job populates this cache.
template<class Range>
std::optional<std::size_t> nextMistake(Range const& rows, MistakeFilter filter, std::optional<std::size_t> previous) {
    auto const count = rows.size();
    auto const start = previous && *previous < count ? (*previous + 1) % count : 0;
    for (std::size_t i = 0; i < count; ++i) {
        auto const index = (start + i) % count;
        if (matchesFilter(rows[index].kind, filter)) return index;
    }
    return std::nullopt;
}
struct RequiredItemRule {
    std::string_view alias; // empty: use existing native block->item resolver
    unsigned quantity{1};
};
inline RequiredItemRule requiredItemRule(std::string_view name, bool upperDoor = false, bool bedHead = false, bool ownerVisible = true) {
    if (upperDoor || bedHead) return {{}, ownerVisible ? 0u : 1u};
    if (name == "minecraft:wall_torch") return {"minecraft:torch", 1};
    if (name == "minecraft:redstone_wall_torch") return {"minecraft:redstone_torch", 1};
    if (name == "minecraft:soul_wall_torch") return {"minecraft:soul_torch", 1};
    // Bedrock has separate double-slab block types. Native item conversion
    // retains the wood/stone/aux variant; quantity is a separate pure rule.
    if (name.find("double") != name.npos && name.find("slab") != name.npos) return {{}, 2};
    return {};
}
struct MaterialCount {
    std::uint64_t total{}, correct{}, present{};
    // "Correct" means every state is right. "Present" is deliberately
    // material-only: a stair facing the wrong direction is already owned and
    // should not inflate the number of NEW material items needed.
    std::uint64_t remaining() const { return total - (std::min)(total, present); }
    void add(unsigned quantity, VerificationState state) {
        total += quantity;
        if (state == VerificationState::Correct) correct += quantity;
        if (state == VerificationState::Correct || state == VerificationState::WrongState)
            present += quantity;
    }
};
} // namespace lholo::structure
