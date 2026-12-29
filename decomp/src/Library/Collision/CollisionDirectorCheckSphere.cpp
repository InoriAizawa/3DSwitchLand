#include "Library/Collision/CollisionDirectorCheckSphere.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

s32 al::CollisionDirector::checkStrikeSphere(const sead::Vector3f& center, f32 radius)
{
    al::SphereCheckInfo checkParam;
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
    checkParam.mPosition = (sead::Vector3f*)&center;
    checkParam.mPartsFilter = NULL;
    checkParam.mTriangleFilter = NULL;
    checkParam.mRadius = radius;
    checkParam.mPartsFilter = mPartsFilter;
    checkParam.mTriangleFilter = mTriangleFilter;
    al::CollisionPartsKeeperBase* partsKeeper = mPartsKeeper;
    s32 hitNum = partsKeeper->checkStrikeSphereForPlayer(mSphereHitInfoPool, checkParam);
    mPartsFilter = NULL;
    mTriangleFilter = NULL;
    return hitNum;
}
