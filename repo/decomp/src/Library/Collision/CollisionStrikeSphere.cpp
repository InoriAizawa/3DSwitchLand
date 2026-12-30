#include "Library/Collision/CollisionStrikeSphere.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/TentenParts.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TentenNrvBlowDown.hpp"
#include "Library/Nerve/TentenNrvHipDropDown.hpp"
#include "Library/Nerve/TentenNrvPressDown.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

s32 al::CollisionDirector::checkStrikeSphere(const sead::Vector3f& position, bool isMovingReaction, f32 radius)
{
    al::SphereCheckInfo query;
    al::SphereHitInfoPool* sphereHitInfoPool = mSphereHitInfoPool;
    s32 i = 0;
    if (sphereHitInfoPool->mHitInfoNum > 0) {
        do {
            al::SphereHitInfo* hitInfos = sphereHitInfoPool->mHitInfos[i];
            i++;
            hitInfos->mTriangle.mCollisionParts = (al::CollisionParts*)sphereHitInfoPool->mFreeHitInfo;
            sphereHitInfoPool->mFreeHitInfo = hitInfos;
        } while (sphereHitInfoPool->mHitInfoNum > i);
    }
    sphereHitInfoPool->mHitInfoNum = 0;
    query.mPosition = (sead::Vector3f*)&position;
    query.mPartsFilter = NULL;
    query.mTriangleFilter = NULL;
    query.mRadius = radius;
    query.mPartsFilter = mPartsFilter;
    query.mTriangleFilter = mTriangleFilter;
    al::CollisionPartsKeeperBase* partsKeeper = mPartsKeeper;
    s32 hitNum = partsKeeper->checkStrikeSphere(mSphereHitInfoPool, query, isMovingReaction);
    mPartsFilter = NULL;
    mTriangleFilter = NULL;
    return hitNum;
}

void al::moveToNearestRail(al::LiveActor* actor, const sead::Vector3f& position)
{
    actor->mRailKeeper->mRailRider->moveToNearestRail(position);
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}

bool isTentenDefeated(al::LiveActor* tenten)
{
    bool isDefeated;
    if (!tenten->mFlags.mIsDead && !al::isNerve(tenten, &sTentenNrvBlowDown) && !al::isNerve(tenten, &sTentenNrvPressDown)) {
        isDefeated = al::isNerve(tenten, &sTentenNrvHipDropDown);
        if (!isDefeated) return isDefeated;
    }
    isDefeated = true;
    return isDefeated;
}
