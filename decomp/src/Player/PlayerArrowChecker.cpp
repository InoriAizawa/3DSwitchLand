#include "Player/PlayerArrowHitList.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/Collision/ArrowHitInfo.hpp"
#include "Library/Collision/CollisionCheckArrow.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArrowChecker.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

void PlayerArrowHitList::clear()
{
    mNum = 0;
    mLastCollisionParts = NULL;
}

bool PlayerArrowHitList::add(const sead::Vector3f& pos, const sead::Vector3f& normal, al::CollisionParts* collisionParts, al::Triangle* triangle)
{
    s32 isAdded;
    u32 num = mNum;
    if (num >= mCapacity) {
        isAdded = 0;
    } else {
        sead::Vector3f* position = &mPositions[num];
        position->x = pos.x;
        position->y = pos.y;
        position->z = pos.z;
        u32 num2 = mNum;
        sead::Vector3f* normals = mNormals;
        s32 wordIndex = num2 * 3;
        field<s32>(normals, wordIndex * 4) = bits(normal.x);
        s32 newNormal = (s32)((u8*)normals + wordIndex * 4);
        field<s32>(newNormal, 0x4) = bits(normal.y);
        field<s32>(newNormal, 0x8) = bits(normal.z);
        mLastCollisionParts = collisionParts;
        mCollisionParts[mNum] = collisionParts;
        u32 num3 = mNum;
        al::Triangle* newTriangle = &mTriangles[num3];
        newTriangle->mCollisionParts = triangle->mCollisionParts;
        newTriangle->mPrism = triangle->mPrism;
        newTriangle->mNormals[0] = triangle->mNormals[0];
        newTriangle->mNormals[1] = triangle->mNormals[1];
        newTriangle->mNormals[2] = triangle->mNormals[2];
        newTriangle->mNormals[3] = triangle->mNormals[3];
        newTriangle->mVertices[0] = triangle->mVertices[0];
        newTriangle->mVertices[1] = triangle->mVertices[1];
        newTriangle->mVertices[2] = triangle->mVertices[2];
        mNum = (s32)mNum + 1;
        isAdded = 1;
    }
    return isAdded;
}

PlayerArrowHitList::PlayerArrowHitList(s32 capacity)
{
    s32 vectorSize = capacity * 0xC;
    mCapacity = capacity;
    mNum = 0;
    void* positions = operator new[](vectorSize);
    if (positions) constructArray(positions, (void*)&constructVector3f, 0xC, capacity);
    mPositions = (sead::Vector3f*)positions;
    void* normals = operator new[](vectorSize);
    if (normals) constructArray(normals, (void*)&constructVector3f, 0xC, capacity);
    mNormals = (sead::Vector3f*)normals;
    mLastCollisionParts = NULL;
    mCollisionParts = (al::CollisionParts**)operator new[](capacity << 2);
    void* triangles = operator new[](capacity * 0x5C);
    if (triangles) constructArray(triangles, (void*)&construct<al::Triangle>, 0x5C, capacity);
    mTriangles = (al::Triangle*)triangles;
}

s32 PlayerArrowChecker::getHitFloorCode(s32 index)
{
    return rp::getPlayerFloorCode(*mHitList->getTriangle(index));
}

bool PlayerArrowChecker::check(const sead::Vector3f& start, const sead::Vector3f& arrow)
{
    mHitList->clear();
    s32 hitNum = al::checkStrikeArrow(start, arrow, NULL, NULL);
    for (s32 i = 0; (u32)hitNum > (u32)i; i++) {
        al::ArrowHitInfo* hitInfo = al::getStrikeArrowInfo(i);
        mHitList->add(hitInfo->mHitPosition, hitInfo->mTriangle.mNormals[0], hitInfo->mTriangle.mCollisionParts, &hitInfo->mTriangle);
    }
    u32 num = mHitList->mNum;
    if ((s32)num != 0) num = 1;
    return num;
}

PlayerArrowChecker::PlayerArrowChecker()
{
    mHitList = new PlayerArrowHitList(16);
}

al::Triangle* PlayerArrowHitList::getTriangle(s32 index)
{
    return &mTriangles[index];
}

al::ArrowHitInfo* al::getStrikeArrowInfo(u32 index)
{
    return al::getLiveActorKit()->mCollisionDirector->getStrikeArrowInfo(index);
}

s32 PlayerArrowChecker::getHitWallCode(s32 index)
{
    return al::getWallCode(*mHitList->getTriangle(index));
}

s32 PlayerArrowChecker::getHitSoundCode(s32 index)
{
    return al::getTriangleSoundCode(*mHitList->getTriangle(index));
}

al::CollisionParts* PlayerArrowChecker::getHitCollisionParts(s32 index)
{
    return mHitList->mCollisionParts[index];
}

s32 PlayerArrowChecker::getHitNum()
{
    return mHitList->mNum;
}

sead::Vector3f& PlayerArrowChecker::getHitPos(s32 index)
{
    return mHitList->mPositions[index];
}

sead::Vector3f& PlayerArrowChecker::getHitNormal(s32 index)
{
    return mHitList->mNormals[index];
}
