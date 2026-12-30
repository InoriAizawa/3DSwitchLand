#include "Enemy/WalkerWanderAreaTarget.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool WalkerWanderArea::isNearTarget(al::LiveActor* actor, f32 distance)
{
    sead::Vector3f toTarget;
    f32 targetX = mTarget.x;
    f32 targetY = mTarget.y;
    toTarget.z = mTarget.z;
    toTarget.x = targetX;
    toTarget.y = targetY;
    toTarget.setSub(toTarget, al::getTrans(actor));
    al::verticalizeVec(&toTarget, al::getGravity(actor), toTarget);
    f32 toTargetX = toTarget.x;
    f32 toTargetY = toTarget.y;
    f32 toTargetZ = toTarget.z;
    return __builtin_sqrtf(toTargetX * toTargetX + toTargetY * toTargetY + toTargetZ * toTargetZ) < distance ? 1 : 0;
}

bool rp::isAnyBoomerangAlive(sead::PtrArrayImpl* boomerangs)
{
    void** ptrs = boomerangs->mPtrs;
    for (;;) {
        if (ptrs == &boomerangs->mPtrs[boomerangs->mPtrNum]) return false;
        if (field<s8>(*ptrs, 0x54) == 0) break;
        ptrs = &ptrs[1];
    }
    return true;
}
