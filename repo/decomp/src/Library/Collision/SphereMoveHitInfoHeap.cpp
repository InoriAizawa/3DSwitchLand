#include "Library/Collision/SphereMoveHitInfoHeap.hpp"

#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Types.hpp"

void al::adjustSphereMoveHitInfoHeap(al::SphereMoveHitInfo* hitInfos, s32 hole, s32 num, al::SphereMoveHitInfo value, void* isLess)
{
    bool (*less)(const al::SphereMoveHitInfo&, const al::SphereMoveHitInfo&) = (bool (*)(const al::SphereMoveHitInfo&, const al::SphereMoveHitInfo&))isLess;
    s32 top = hole;
    s32 child = 2 * hole + 2;
    while (child < num) {
        if (less(hitInfos[child], hitInfos[child - 1])) child--;
        hitInfos[hole] = hitInfos[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == num) {
        hitInfos[hole] = hitInfos[child - 1];
        hole = child - 1;
    }

    al::SphereMoveHitInfo pushed = value;
    s32 parent = (hole - 1) / 2;
    while (hole > top && less(hitInfos[parent], pushed)) {
        hitInfos[hole] = hitInfos[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    hitInfos[hole] = pushed;
}
