#include "Player/Triangle.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerSphereChecker.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 data_003F0F70[];

void PlayerSphereHitList::clear()
{
    mNum = 0;
}

bool PlayerSphereHitList::add(const sead::Vector3f& pos, const sead::Vector3f& normal, const sead::Vector3f& movingReaction, f32 depth, al::CollisionParts* collisionParts, al::Triangle* triangle)
{
    s32 v;
    u32 num = mNum;
    if (num >= mCapacity) {
        v = 0;
    } else {
        sead::Vector3f* vector3f = &mPositions[num];
        vector3f->x = pos.x;
        vector3f->y = pos.y;
        vector3f->z = pos.z;
        u32 num2 = mNum;
        sead::Vector3f* vector3f2 = &mNormals[num2];
        vector3f2->x = normal.x;
        vector3f2->y = normal.y;
        vector3f2->z = normal.z;
        mDepths[mNum] = depth;
        u32 num3 = mNum;
        sead::Vector3f* vector3f3 = &mMovingReactions[num3];
        vector3f3->x = movingReaction.x;
        vector3f3->y = movingReaction.y;
        vector3f3->z = movingReaction.z;
        mCollisionParts[mNum] = collisionParts;
        u32 num4 = mNum;
        al::Triangle* triangle2 = &mTriangles[num4];
        triangle2->mCollisionParts = triangle->mCollisionParts;
        triangle2->mPrism = triangle->mPrism;
        triangle2->mNormals[0] = triangle->mNormals[0];
        triangle2->mNormals[1] = triangle->mNormals[1];
        triangle2->mNormals[2] = triangle->mNormals[2];
        triangle2->mNormals[3] = triangle->mNormals[3];
        triangle2->mVertices[0] = triangle->mVertices[0];
        triangle2->mVertices[1] = triangle->mVertices[1];
        triangle2->mVertices[2] = triangle->mVertices[2];
        mNum = (s32)mNum + 1;
        mLastCollisionParts = collisionParts;
        v = 1;
    }
    return v;
}

PlayerSphereHitList::PlayerSphereHitList(s32 capacity)
{
    s32 v = capacity * 0xC;
    mCapacity = capacity;
    mNum = 0;
    void* p = operator new[](v);
    if (p) constructArray(p, (void*)&constructVector3f, 0xC, capacity);
    mPositions = (sead::Vector3f*)p;
    void* p3 = operator new[](v);
    if (p3) constructArray(p3, (void*)&constructVector3f, 0xC, capacity);
    mNormals = (sead::Vector3f*)p3;
    mDepths = (f32*)operator new[](capacity << 2);
    void* p5 = operator new[](v);
    if (p5) constructArray(p5, (void*)&constructVector3f, 0xC, capacity);
    mMovingReactions = (sead::Vector3f*)p5;
    mLastCollisionParts = NULL;
    mCollisionParts = (al::CollisionParts**)operator new[](capacity << 2);
    void* p7 = operator new[](capacity * 0x5C);
    if (p7) constructArray(p7, (void*)&construct<al::Triangle>, 0x5C, capacity);
    mTriangles = (al::Triangle*)p7;
}

s32 rp::getPlayerFloorCode(const al::Triangle& triangle)
{
    s32 i = 0;
    for (;;) {
        s32 v = al::getFloorCode(triangle);
        if (v == data_003F0F70[i]) break;
        i++;
        if ((u32)i >= 4) return 0;
    }
    return i;
}

bool PlayerSphereChecker::check(const sead::Vector3f& center, f32 radius)
{
    mHitList->clear();
    s32 v2 = al::checkStrikeSphere(center, NULL, NULL, radius);
    for (s32 i = 0; (u32)v2 > (u32)i; i++) {
        al::SphereHitInfo* sphereHitInfo = al::getStrikeSphereInfo(i);
        mHitList->add(sphereHitInfo->mHitPosition, sphereHitInfo->mTriangle.mNormals[0], sphereHitInfo->mMovingReaction, sphereHitInfo->mDepth, sphereHitInfo->mTriangle.mCollisionParts, &sphereHitInfo->mTriangle);
    }
    u32 num = mHitList->mNum;
    if ((s32)num != 0) num = 1;
    return num;
}

PlayerSphereChecker::PlayerSphereChecker()
{
    mHitList = new PlayerSphereHitList(16);
}

al::SphereHitInfo* al::getStrikeSphereInfo(u32 index)
{
    return al::getLiveActorKit()->mCollisionDirector->getStrikeSphereInfo(index);
}

al::SphereHitInfo* al::CollisionDirector::getStrikeSphereInfo(s32 index)
{
    return mSphereHitInfoPool->mHitInfos[index];
}

s32 al::checkStrikeSphere(const sead::Vector3f& center, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
    collisionDirector->mPartsFilter = partsFilter;
    collisionDirector->mTriangleFilter = triangleFilter;
    return collisionDirector->checkStrikeSphere(center, radius);
}

al::Triangle* PlayerSphereHitList::getTriangle(s32 index)
{
    return &mTriangles[index];
}

s32 PlayerSphereChecker::getHitFloorCode(s32 index)
{
    return rp::getPlayerFloorCode(*mHitList->getTriangle(index));
}

s32 PlayerSphereChecker::getHitWallCode(s32 index)
{
    return al::getWallCode(*mHitList->getTriangle(index));
}

s32 PlayerSphereChecker::getHitSoundCode(s32 index)
{
    return al::getTriangleSoundCode(*mHitList->getTriangle(index));
}

al::CollisionParts* PlayerSphereChecker::getHitCollisionParts(s32 index)
{
    return mHitList->mCollisionParts[index];
}

sead::Vector3f& PlayerSphereChecker::getHitMovingReaction(s32 index)
{
    sead::Vector3f* vector3f;
    if (mHitList->getTriangle(index) && al::getConnectedSensor(*(al::SphereHitInfo*)mHitList->getTriangle(index)) && al::isSensorHostName(al::getConnectedSensor(*(al::SphereHitInfo*)mHitList->getTriangle(index)), "TrickTeresaWarpLift")) {
        vector3f = (sead::Vector3f*)&sead::Vector3f::zero;
    } else {
        vector3f = &mHitList->mMovingReactions[index];
    }
    return *vector3f;
}

s32 PlayerSphereChecker::getHitNum()
{
    return mHitList->mNum;
}

sead::Vector3f& PlayerSphereChecker::getHitPos(s32 index)
{
    return mHitList->mPositions[index];
}

f32 PlayerSphereChecker::getHitDepth(s32 index)
{
    return mHitList->mDepths[index];
}

sead::Vector3f& PlayerSphereChecker::getHitNormal(s32 index)
{
    return mHitList->mNormals[index];
}
