#include "Player/PlayerSphereMoveChecker.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

bool PlayerSphereMoveChecker::check(const sead::Vector3f& start, const sead::Vector3f& move, f32 radius)
{
    s32 isHit;
    s32 hitNum = al::checkStrikeSphereMove(mHitInfos, mHitNumMax, start, move, NULL, NULL, radius);
    mHitNum = hitNum;
    for (s32 i = 0; (u32)hitNum > (u32)i; i++) {
        s32 v2 = i * 9;
        s32 v3 = v2 * 3;
        mHitDistances[i] = field<f32>(mHitInfos, v3 * 4);
        copy<3>(&mHitPositions[i], (u8*)mHitInfos + v3 * 4 + 0x4);
        al::Triangle* triangle = &mHitTriangles[i];
        s32 srcTriangle = (s32)((u8*)mHitInfos + v3 * 4 + 0x10);
        triangle->mCollisionParts = (al::CollisionParts*)field<s32>(srcTriangle, 0x0);
        triangle->mPrism = (void*)field<s32>(srcTriangle, 0x4);
        triangle->mNormals[0].x = field<f32>(srcTriangle, 0x8);
        triangle->mNormals[0].y = field<f32>(srcTriangle, 0xC);
        triangle->mNormals[0].z = field<f32>(srcTriangle, 0x10);
        triangle->mNormals[1].x = field<f32>(srcTriangle, 0x14);
        triangle->mNormals[1].y = field<f32>(srcTriangle, 0x18);
        triangle->mNormals[1].z = field<f32>(srcTriangle, 0x1C);
        triangle->mNormals[2].x = field<f32>(srcTriangle, 0x20);
        triangle->mNormals[2].y = field<f32>(srcTriangle, 0x24);
        triangle->mNormals[2].z = field<f32>(srcTriangle, 0x28);
        triangle->mNormals[3].x = field<f32>(srcTriangle, 0x2C);
        triangle->mNormals[3].y = field<f32>(srcTriangle, 0x30);
        triangle->mNormals[3].z = field<f32>(srcTriangle, 0x34);
        triangle->mVertices[0].x = field<f32>(srcTriangle, 0x38);
        triangle->mVertices[0].y = field<f32>(srcTriangle, 0x3C);
        triangle->mVertices[0].z = field<f32>(srcTriangle, 0x40);
        triangle->mVertices[1].x = field<f32>(srcTriangle, 0x44);
        triangle->mVertices[1].y = field<f32>(srcTriangle, 0x48);
        triangle->mVertices[1].z = field<f32>(srcTriangle, 0x4C);
        triangle->mVertices[2].x = field<f32>(srcTriangle, 0x50);
        triangle->mVertices[2].y = field<f32>(srcTriangle, 0x54);
        triangle->mVertices[2].z = field<f32>(srcTriangle, 0x58);
        mSortedIndices[i] = i;
        hitNum = mHitNum;
    }
    if ((u32)hitNum > 1) {
        s32 j = 0;
        if (hitNum - 1 == 0) goto L8B;
        do {
            s32 hitNum2 = mHitNum;
            s32 index = j + 1;
            s32 nearestIndex = j;
            if ((u32)hitNum2 > (u32)index) {
                f32* hitDistances = mHitDistances;
                s32* sortedIndices = mSortedIndices;
                do {
                    if (hitDistances[sortedIndices[nearestIndex]] > hitDistances[sortedIndices[index]]) nearestIndex = index;
                    index++;
                } while ((u32)hitNum2 > (u32)index);
            }
            if (nearestIndex != j) {
                s32* sortedIndices2 = mSortedIndices;
                s32 prevSortedIndex = sortedIndices2[j];
                sortedIndices2[j] = sortedIndices2[nearestIndex];
                mSortedIndices[nearestIndex] = prevSortedIndex;
            }
            j++;
        } while ((u32)(mHitNum - 1) > (u32)j);
    }
    isHit = mHitNum;
    if (isHit == 0) return isHit;
L8B:;
    isHit = 1;
    return isHit;
}

PlayerSphereMoveChecker::PlayerSphereMoveChecker(s32 hitNumMax)
{
    mHitNumMax = hitNumMax;
    mHitNum = 0;
    mHitDistances = (f32*)operator new[](hitNumMax << 2);
    void* hitPositions = operator new[](hitNumMax * 0xC);
    if (hitPositions) constructArray(hitPositions, (void*)&constructVector3f, 0xC, hitNumMax);
    mHitPositions = (sead::Vector3f*)hitPositions;
    void* hitTriangles = operator new[](hitNumMax * 0x5C);
    if (hitTriangles) constructArray(hitTriangles, (void*)&construct<al::Triangle>, 0x5C, hitNumMax);
    mHitTriangles = (al::Triangle*)hitTriangles;
    void* hitInfos = operator new[](hitNumMax * 0x6C);
    if (hitInfos) constructArray(hitInfos, (void*)&construct<al::SphereMoveHitInfo>, 0x6C, hitNumMax);
    mHitInfos = (al::SphereMoveHitInfo*)hitInfos;
    unk1C = 0;
    mSortedIndices = (s32*)operator new[](hitNumMax << 2);
}
