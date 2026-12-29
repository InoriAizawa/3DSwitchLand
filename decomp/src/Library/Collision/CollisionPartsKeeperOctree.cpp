#include "Library/Collision/CollisionPartsKeeperOctree.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/AlSphereInterpolator.hpp"
#include "Library/Collision/ArrowHitInfo.hpp"
#include "Library/Collision/CheckInfoBase.hpp"
#include "Library/Collision/CollisionLocation.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/CollisionPartsOctreePoolNode.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Sead/Vector3u.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003AEAC4[];

bool al::isOutOfSphere(al::CollisionParts* parts, const sead::Vector3f& position, f32 radius)
{
    s32 isOut;
    f32 radiusSum = parts->mBoundingRadius + radius;
    f32 partsY = parts->mBaseMtx.m[1][3];
    f32 distX = parts->mBaseMtx.m[0][3] - position.x;
    f32 partsZ = parts->mBaseMtx.m[2][3];
    if (!(distX > 0.0f)) distX = -distX;
    if (!(distX > radiusSum)) {
        f32 distY = partsY - position.y;
        if (!(distY > 0.0f)) distY = -distY;
        if (!(distY > radiusSum)) {
            f32 distZ = partsZ - position.z;
            if (!(distZ > 0.0f)) distZ = -distZ;
            if (!(distZ > radiusSum) && !(radiusSum * radiusSum < distX * distX + distY * distY + distZ * distZ)) {
                isOut = 0;
                return isOut;
            }
        }
    }
    isOut = 1;
    return isOut;
}

void al::CollisionParts::updateMtx()
{
    f32 z;
    f32 y;
    f32 m = mNextBaseMtx.m[0][0];
    f32 m2 = mBaseMtx.m[0][0];
    if (field<u8>(this, 0x142) == 0 && field<u8>(this, 0x143) == 0) {
        if (m == m2 && mNextBaseMtx.m[0][1] == mBaseMtx.m[0][1] && mNextBaseMtx.m[0][2] == mBaseMtx.m[0][2] && mNextBaseMtx.m[0][3] == mBaseMtx.m[0][3] && mNextBaseMtx.m[1][0] == mBaseMtx.m[1][0] && mNextBaseMtx.m[1][1] == mBaseMtx.m[1][1] && mNextBaseMtx.m[1][2] == mBaseMtx.m[1][2] && mNextBaseMtx.m[1][3] == mBaseMtx.m[1][3] && mNextBaseMtx.m[2][0] == mBaseMtx.m[2][0] && mNextBaseMtx.m[2][1] == mBaseMtx.m[2][1] && mNextBaseMtx.m[2][2] == mBaseMtx.m[2][2] && mNextBaseMtx.m[2][3] == mBaseMtx.m[2][3]) mFramesSinceMoved++;
    } else {
        if (m != m2 || mNextBaseMtx.m[0][1] != mBaseMtx.m[0][1] || mNextBaseMtx.m[0][2] != mBaseMtx.m[0][2] || mNextBaseMtx.m[0][3] != mBaseMtx.m[0][3] || mNextBaseMtx.m[1][0] != mBaseMtx.m[1][0] || mNextBaseMtx.m[1][1] != mBaseMtx.m[1][1] || mNextBaseMtx.m[1][2] != mBaseMtx.m[1][2] || mNextBaseMtx.m[1][3] != mBaseMtx.m[1][3] || mNextBaseMtx.m[2][0] != mBaseMtx.m[2][0] || mNextBaseMtx.m[2][1] != mBaseMtx.m[2][1] || mNextBaseMtx.m[2][2] != mBaseMtx.m[2][2] || mNextBaseMtx.m[2][3] != mBaseMtx.m[2][3]) {
            u8 v = field<u8>(this, 0x143);
            if (v != 0) mFramesSinceMoved = 1;
            if (v == 0) mFramesSinceMoved = 0;
            f32 x4 = makeEqualScale(&mNextBaseMtx);
            f32 baseScale = mBaseScale;
            mBaseMtxScale.x = x4;
            mBaseMtxScale.y = x4;
            mBaseMtxScale.z = x4;
            if (!al::isNearZero(x4 - baseScale, 0.001f)) {
                mBaseScale = x4;
                mBoundingRadius = mCollisionServer->mFarthestVertexDistance * x4;
            }
        } else {
            mFramesSinceMoved++;
        }
        s32 framesSinceMoved = mFramesSinceMoved;
        field<u8>(this, 0x143) = 0;
        if (framesSinceMoved < 2) {
            copyMatrix(&mPrevBaseMtx, &mBaseMtx);
            copyMatrix(&mBaseMtx, &mNextBaseMtx);
            copyMatrix(&mPrevBaseInvMtx, &mBaseInvMtx);
            invertMatrix(&mBaseInvMtx, &mBaseMtx);
            al::calcMtxScale(&mInvMtxScale, mBaseInvMtx);
            z = mInvMtxScale.z;
            f32 x26 = mInvMtxScale.x;
            y = mInvMtxScale.y;
            mInvScale = (x26 + y + z) * 0.33333334f;
            mInvScaleReciprocal = 3.0f / (x26 + y + z);
        }
    }
}

u32 al::KCollisionServer::checkSphere(const sead::Vector3f& position, u32 maxHitNum, al::KCHitInfoBuffer* hitInfos, f32 radius)
{
    s32 distance;
    s32 location[2];
    s32 blockPos[15];
    sead::Vector3u areaMin;
    sead::Vector3u areaMax;
    sead::Vector3f boxMin;
    sead::Vector3f boxMax;
    s32 b4c[6];
    f32 z;
    u16 p22;
    s32 v15;
    u32 v16;
    s32 v17;
    u32 v18;
    s32 v19;
    u32 z2;
    (f32&)b4c[4] = radius;
    (f32&)distance = 0.0f;
    field<u8>(location, 0x0) = 0;
    boxMax.x = position.x + radius;
    boxMax.y = position.y + radius;
    boxMax.z = position.z + radius;
    boxMin.x = position.x - radius;
    boxMin.y = position.y - radius;
    z = position.z;
    field<s32>(blockPos, 0x1C) = 0;
    field<s32>(blockPos, 0x14) = 0;
    s32 prevBlock = 0;
    boxMin.z = z - radius;
    s32 v2 = calcBlockArea(&areaMin, &areaMax, boxMin, boxMax);
    if (v2 != 0) {
        field<s32>(blockPos, 0x8) = areaMin.z;
        field<s32>(blockPos, 0x38) = (s32)location;
        do {
            field<s32>(blockPos, 0x4) = areaMin.y;
            field<s32>(blockPos, 0xC) = 0xF4240;
            do {
                u32 x3 = areaMin.x;
                s32 stepY = 0xF4240;
                field<s32>(blockPos, 0x10) = 0;
                field<s32>(blockPos, 0x0) = x3;
                do {
                    u16* block = searchBlock((s32*)b4c, *(sead::Vector3u*)blockPos);
                    s32 blockSize = lsl(1, b4c[0]);
                    s32 restZ = blockSize - (field<s32>(blockPos, 0x8) & blockSize - 1);
                    s32 restX = blockSize - (field<s32>(blockPos, 0x0) & blockSize - 1);
                    s32 v8 = field<s32>(blockPos, 0x10);
                    s32 restY = blockSize - (field<s32>(blockPos, 0x4) & blockSize - 1);
                    if (field<s32>(blockPos, 0xC) > restZ) field<s32>(blockPos, 0xC) = restZ;
                    if (stepY > restY) stepY = restY;
                    if (restY > v8 && block[1] != 0) {
                        field<s32>(blockPos, 0x1C) = (s32)block;
                        field<s32>(blockPos, 0x10) = restY;
                    }
                    if (prevBlock == 0 || (u32)(s32)block != (u32)prevBlock) {
                        u16* prismIndex = &block[1];
                        if (block[1] != 0) {
                            do {
                                al::KCPrismData* prism = &mHeader->mPrisms[*prismIndex];
                                if (!(prism->mHeight <= 0.0f)) {
                                    s32 count = hitInfos->mCount;
                                    s32 hitIndex = 0;
                                    for (;;) {
                                        al::KCHitInfoBuffer* kCHitInfoBuffer = hitInfos;
                                        al::KCHitInfoBuffer* kCHitInfoBuffer2 = hitInfos;
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) {
                                            kCHitInfoBuffer = (al::KCHitInfoBuffer*)hitIndex;
                                            kCHitInfoBuffer2 = (al::KCHitInfoBuffer*)count;
                                        }
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) break;
                                        s32 capacity = hitInfos->mCapacity;
                                        s32 bufferIndex = hitInfos->mHead + hitIndex;
                                        if (capacity <= bufferIndex) bufferIndex -= capacity;
                                        if (hitInfos->mBuffer[bufferIndex].mPrism == prism) break;
                                        hitIndex++;
                                    }
                                    if (hitInfos == hitInfos && hitIndex == count && hitSphere(prism, position, (f32*)&distance, radius, (CollisionLocation*)field<s32>(blockPos, 0x38)) && maxHitNum > (u32)field<s32>(blockPos, 0x14)) {
                                        s32 count2 = hitInfos->mCount;
                                        s32 capacity2 = hitInfos->mCapacity;
                                        if (count2 < capacity2) {
                                            hitInfos->mCount = count2 + 1;
                                            s32 newIndex = count2 + hitInfos->mHead;
                                            if (newIndex >= capacity2) newIndex -= capacity2;
                                            al::KCHitInfo* hitInfo = &hitInfos->mBuffer[newIndex];
                                            f32 distance2 = flt(distance);
                                            s32 v14 = field<s32>(location, 0x0);
                                            hitInfo->mPrism = prism;
                                            hitInfo->mDistance = distance2;
                                            field<s32>(hitInfo, 0x8) = v14;
                                        }
                                        field<s32>(blockPos, 0x14)++;
                                    }
                                }
                                p22 = prismIndex[1];
                                prismIndex = &prismIndex[1];
                            } while (p22 != 0);
                        }
                    }
                    v15 = field<s32>(blockPos, 0x0) + restX;
                    v16 = areaMax.x;
                    field<s32>(blockPos, 0x0) = v15;
                } while ((u32)v15 <= v16);
                prevBlock = field<s32>(blockPos, 0x1C);
                v17 = field<s32>(blockPos, 0x4) + stepY;
                v18 = areaMax.y;
                field<s32>(blockPos, 0x4) = v17;
            } while ((u32)v17 <= v18);
            v19 = field<s32>(blockPos, 0xC) + field<s32>(blockPos, 0x8);
            z2 = areaMax.z;
            field<s32>(blockPos, 0x8) = v19;
        } while ((u32)v19 <= z2);
        v2 = field<s32>(blockPos, 0x14);
    }
    return v2;
}

u32 al::KCollisionServer::checkSphereForPlayer(const sead::Vector3f& position, u32 maxHitNum, al::KCHitInfoBuffer* hitInfos, f32 radius)
{
    s32 distance;
    s32 location[2];
    s32 blockPos[15];
    sead::Vector3u areaMin;
    sead::Vector3u areaMax;
    sead::Vector3f boxMin;
    sead::Vector3f boxMax;
    s32 b4c[4];
    f32 z;
    u16 p22;
    s32 v15;
    u32 v16;
    s32 v17;
    u32 v18;
    s32 v19;
    u32 z2;
    (f32&)distance = 0.0f;
    field<u8>(location, 0x0) = 0;
    boxMax.x = position.x + radius;
    boxMax.y = position.y + radius;
    boxMax.z = position.z + radius;
    boxMin.x = position.x - radius;
    boxMin.y = position.y - radius;
    z = position.z;
    field<s32>(blockPos, 0x1C) = 0;
    field<s32>(blockPos, 0x14) = 0;
    s32 prevBlock = 0;
    boxMin.z = z - radius;
    s32 v2 = calcBlockArea(&areaMin, &areaMax, boxMin, boxMax);
    if (v2 != 0) {
        field<s32>(blockPos, 0x8) = areaMin.z;
        field<s32>(blockPos, 0x38) = (s32)location;
        do {
            field<s32>(blockPos, 0x4) = areaMin.y;
            field<s32>(blockPos, 0xC) = 0xF4240;
            do {
                u32 x3 = areaMin.x;
                s32 stepY = 0xF4240;
                field<s32>(blockPos, 0x10) = 0;
                field<s32>(blockPos, 0x0) = x3;
                do {
                    u16* block = searchBlock((s32*)b4c, *(sead::Vector3u*)blockPos);
                    s32 blockSize = lsl(1, b4c[0]);
                    s32 restZ = blockSize - (field<s32>(blockPos, 0x8) & blockSize - 1);
                    s32 restX = blockSize - (field<s32>(blockPos, 0x0) & blockSize - 1);
                    s32 v8 = field<s32>(blockPos, 0x10);
                    s32 restY = blockSize - (field<s32>(blockPos, 0x4) & blockSize - 1);
                    if (field<s32>(blockPos, 0xC) > restZ) field<s32>(blockPos, 0xC) = restZ;
                    if (stepY > restY) stepY = restY;
                    if (restY > v8 && block[1] != 0) {
                        field<s32>(blockPos, 0x1C) = (s32)block;
                        field<s32>(blockPos, 0x10) = restY;
                    }
                    if (prevBlock == 0 || (u32)(s32)block != (u32)prevBlock) {
                        u16* prismIndex = &block[1];
                        if (block[1] != 0) {
                            do {
                                al::KCPrismData* prism = &mHeader->mPrisms[*prismIndex];
                                if (!(prism->mHeight <= 0.0f)) {
                                    s32 count = hitInfos->mCount;
                                    s32 hitIndex = 0;
                                    for (;;) {
                                        al::KCHitInfoBuffer* kCHitInfoBuffer = hitInfos;
                                        al::KCHitInfoBuffer* kCHitInfoBuffer2 = hitInfos;
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) {
                                            kCHitInfoBuffer = (al::KCHitInfoBuffer*)hitIndex;
                                            kCHitInfoBuffer2 = (al::KCHitInfoBuffer*)count;
                                        }
                                        if (kCHitInfoBuffer == kCHitInfoBuffer2) break;
                                        s32 capacity = hitInfos->mCapacity;
                                        s32 bufferIndex = hitInfos->mHead + hitIndex;
                                        if (capacity <= bufferIndex) bufferIndex -= capacity;
                                        if (hitInfos->mBuffer[bufferIndex].mPrism == prism) break;
                                        hitIndex++;
                                    }
                                    if (hitInfos == hitInfos && hitIndex == count && hitSphereForPlayer(prism, position, (f32*)&distance, radius, (CollisionLocation*)field<s32>(blockPos, 0x38)) && maxHitNum > (u32)field<s32>(blockPos, 0x14)) {
                                        s32 count2 = hitInfos->mCount;
                                        s32 capacity2 = hitInfos->mCapacity;
                                        if (count2 < capacity2) {
                                            hitInfos->mCount = count2 + 1;
                                            s32 newIndex = count2 + hitInfos->mHead;
                                            if (newIndex >= capacity2) newIndex -= capacity2;
                                            al::KCHitInfo* hitInfo = &hitInfos->mBuffer[newIndex];
                                            f32 distance2 = flt(distance);
                                            s32 v14 = field<s32>(location, 0x0);
                                            hitInfo->mPrism = prism;
                                            hitInfo->mDistance = distance2;
                                            field<s32>(hitInfo, 0x8) = v14;
                                        }
                                        field<s32>(blockPos, 0x14)++;
                                    }
                                }
                                p22 = prismIndex[1];
                                prismIndex = &prismIndex[1];
                            } while (p22 != 0);
                        }
                    }
                    v15 = field<s32>(blockPos, 0x0) + restX;
                    v16 = areaMax.x;
                    field<s32>(blockPos, 0x0) = v15;
                } while ((u32)v15 <= v16);
                prevBlock = field<s32>(blockPos, 0x1C);
                v17 = field<s32>(blockPos, 0x4) + stepY;
                v18 = areaMax.y;
                field<s32>(blockPos, 0x4) = v17;
            } while ((u32)v17 <= v18);
            v19 = field<s32>(blockPos, 0xC) + field<s32>(blockPos, 0x8);
            z2 = areaMax.z;
            field<s32>(blockPos, 0x8) = v19;
        } while ((u32)v19 <= z2);
        v2 = field<s32>(blockPos, 0x14);
    }
    return v2;
}

// Checks the collision parts of one box; the answer is how many triangles were hit.
s32 al::checkStrikeArrowList(al::ArrowHitInfoPool* pool, sead::ListImpl* partsList, const al::ArrowCheckInfo& info)
{
    sead::Vector3f center;
    s32 hitNum = 0;
    sead::ListNode* next = partsList->mStartEnd.mNext;
    while ((s32)next != (s32)partsList) {
        al::CollisionParts* parts = (al::CollisionParts*)field<s32>(next, 0x8);
        if (!al::isInvalidParts(parts, (al::CheckInfoBase*)&info)) {
            center.x = parts->mBaseMtx.m[0][3];
            center.y = parts->mBaseMtx.m[1][3];
            center.z = parts->mBaseMtx.m[2][3];
            f32 boundingRadius = parts->mBoundingRadius;
            if (al::isInBox(center, info.mBox, boundingRadius) && al::checkHitSegmentSphere(center, *info.mPosition, info.mEnd, NULL, boundingRadius, NULL)) {
                hitNum = hitNum + parts->checkStrikeArrow(pool, *info.mPosition, *info.mArrow, info.mTriangleFilter);
                if (pool->mMaxHitInfoNum <= pool->mHitInfoNum) break;
            }
        }
        next = next->mNext;
    }
    return hitNum;
}

void al::CollisionParts::update()
{
    if (mIsValid) {
        updateMtx();
        if (mIsJustValidated) mIsJustValidated = false;
    }
}

s32 al::checkStrikeSphereList(al::SphereHitInfoPool* pool, sead::ListImpl* partsList, const al::SphereCheckInfo& info, s32 isMovingReaction)
{
    s32 hitNum = 0;
    for (sead::ListNode* node = partsList->mStartEnd.mNext; node != &partsList->mStartEnd; node = node->mNext) {
        al::CollisionParts* parts = ((al::CollisionParts*)node)->mListData;
        if (al::isInvalidParts(parts, (al::CheckInfoBase*)&info) || al::isOutOfSphere(parts, *info.mPosition, info.mRadius)) continue;
        hitNum += parts->checkStrikeSphere(pool, *info.mPosition, isMovingReaction, info.mRadius, info.mTriangleFilter);
        if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) break;
    }
    return hitNum;
}

void al::CollisionPartsKeeperOctree::addCollisionParts(al::CollisionParts* parts)
{
    sead::BoundBox3f partsBox;
    sead::Vector3f center;
    f32 y;
    f32 z;
    f32 boundingRadius = parts->mBoundingRadius;
    center.x = parts->mBaseMtx.m[0][3];
    center.y = parts->mBaseMtx.m[1][3];
    center.z = parts->mBaseMtx.m[2][3];
    partsBox.mMin.x = 3.40282347e38f;
    partsBox.mMin.y = 3.40282347e38f;
    partsBox.mMin.z = 3.40282347e38f;
    partsBox.mMax.x = -3.40282347e38f;
    partsBox.mMax.y = -3.40282347e38f;
    partsBox.mMax.z = -3.40282347e38f;
    f32 size = boundingRadius * 2.0f;
    partsBox.set(center, size, size, size);
    f32 x6 = mBox.mMin.x;
    f32 x7 = partsBox.mMin.x;
    if (x6 > x7) x6 = x7;
    y = mBox.mMin.y;
    mBox.mMin.x = x6;
    f32 y2 = partsBox.mMin.y;
    if (y > y2) y = y2;
    z = mBox.mMin.z;
    mBox.mMin.y = y;
    f32 z2 = partsBox.mMin.z;
    if (z > z2) z = z2;
    f32 x8 = mBox.mMax.x;
    mBox.mMin.z = z;
    f32 x9 = partsBox.mMax.x;
    if (!(x8 > x9)) x8 = x9;
    f32 y3 = mBox.mMax.y;
    mBox.mMax.x = x8;
    f32 y4 = partsBox.mMax.y;
    if (!(y3 > y4)) y3 = y4;
    f32 z3 = mBox.mMax.z;
    mBox.mMax.y = y3;
    f32 z4 = partsBox.mMax.z;
    if (!(z3 > z4)) z3 = z4;
    mBox.mMax.z = z3;
    al::addToCollisionPartsList(&mUnplacedList, parts);
}

void al::CollisionPartsKeeperOctree::connectToCollisionPartsList(al::CollisionParts* parts)
{
    if (!mIsInitEnd) return;
    placeParts(&mRootNode, parts);
}

void al::CollisionPartsKeeperOctree::disconnectToCollisionPartsList(al::CollisionParts* parts)
{
    al::CollisionParts* isInitEnd = (al::CollisionParts*)mIsInitEnd;
    if (isInitEnd) {
        sead::ListImpl* list = parts->mList;
        isInitEnd = parts;
        if (list) {
            isInitEnd->mList = NULL;
            isInitEnd->mListNode.erase();
            isInitEnd = (al::CollisionParts*)(list->mCount - 1);
            list->mCount = (s32)isInitEnd;
        }
    }
}

// Moves the parts of a box and its children; those that have left it have to find a new one.
void al::CollisionPartsKeeperOctree::updateNode(al::CollisionPartsOctreeNode* node)
{
    sead::ListNode* next = node->mPartsList.mStartEnd.mNext;
    sead::ListNode* next2 = next->mNext;
    while ((s32)next != (s32)&node->mPartsList) {
        al::CollisionParts* parts = (al::CollisionParts*)field<s32>(next, 0x8);
        parts->update();
        if (parts->mFramesSinceMoved == 0) {
            f32 boundingRadius = parts->mBoundingRadius;
            f32 partsX = parts->mBaseMtx.m[0][3];
            f32 partsY = parts->mBaseMtx.m[1][3];
            f32 partsZ = parts->mBaseMtx.m[2][3];
            if (partsX - boundingRadius < node->mBox.mMin.x || node->mBox.mMax.x < partsX + boundingRadius || partsY - boundingRadius < node->mBox.mMin.y || node->mBox.mMax.y < partsY + boundingRadius || partsZ - boundingRadius < node->mBox.mMin.z || partsZ + boundingRadius > node->mBox.mMax.z) al::addToCollisionPartsList(&mUnplacedList, parts);
        }
        next = next2;
        next2 = next2->mNext;
    }
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* child = node->mChildren[i];
        if (child) updateNode(child);
    }
}

void al::CollisionPartsKeeperOctree::endInit()
{
    sead::Vector3f center;
    f32 y = mBox.mMax.y;
    f32 y2 = mBox.mMin.y;
    f32 z = mBox.mMax.z;
    f32 z2 = mBox.mMin.z;
    f32 size = y - y2;
    f32 x2 = mBox.mMax.x;
    f32 x3 = mBox.mMin.x;
    if (!(size > z - z2)) size = z - z2;
    if (x2 - x3 > size) size = x2 - x3;
    mBoxSize = size;
    center.z = (z2 + z) * 0.5f;
    center.x = (x3 + x2) * 0.5f;
    center.y = (y2 + y) * 0.5f;
    f32 boxSize = mBoxSize;
    mRootNode.mBox.set(center, boxSize, boxSize, boxSize);
    mRootNode.mDepth = 0;
    sead::ListNode* next = mUnplacedList.mStartEnd.mNext;
    sead::ListNode* next2 = next->mNext;
    while ((s32)next != (s32)&mUnplacedList) {
        sead::ListNode* parts = (sead::ListNode*)field<s32>(next, 0x8);
        if (field<u8>(parts, 0x140) == 0) {
            s32 partsList = field<s32>(parts, 0xC);
            if (partsList != 0) {
                field<s32>(parts, 0xC) = 0;
                parts->erase();
                field<s32>(partsList, 0x8)--;
            }
        } else {
            placeParts(&mRootNode, (al::CollisionParts*)parts);
        }
        next = next2;
        next2 = next2->mNext;
    }
    mIsInitEnd = true;
}

void al::CollisionPartsKeeperOctree::movement()
{
    updateNode(&mRootNode);
    sead::ListNode* next = mUnplacedList.mStartEnd.mNext;
    sead::ListNode* next2 = next->mNext;
    while ((s32)next != (s32)&mUnplacedList) {
        sead::ListNode* parts = (sead::ListNode*)field<s32>(next, 0x8);
        if (field<u8>(parts, 0x140) == 0) {
            s32 partsList = field<s32>(parts, 0xC);
            if (partsList != 0) {
                field<s32>(parts, 0xC) = 0;
                parts->erase();
                field<s32>(partsList, 0x8)--;
            }
        } else {
            placeParts(&mRootNode, (al::CollisionParts*)parts);
        }
        next = next2;
        next2 = next2->mNext;
    }
}

// The boxes are taken from a pool; the depth limits how small they get.
al::CollisionPartsKeeperOctree::CollisionPartsKeeperOctree(s32 maxNodeNum, s32 maxDepth)
{
    mBox.mMin.x = 3.40282347e38f;
    mBox.mMin.y = 3.40282347e38f;
    mBox.mMin.z = 3.40282347e38f;
    mBox.mMax.x = -3.40282347e38f;
    mBox.mMax.y = -3.40282347e38f;
    mBox.mMax.z = -3.40282347e38f;
    mBoxSize = 0.0f;
    mRootNode.mParent = NULL;
    mRootNode.mBox.mMin.x = 3.40282347e38f;
    mRootNode.mBox.mMin.y = 3.40282347e38f;
    mRootNode.mBox.mMin.z = 3.40282347e38f;
    mRootNode.mBox.mMax.x = -3.40282347e38f;
    mRootNode.mBox.mMax.y = -3.40282347e38f;
    mRootNode.mBox.mMax.z = -3.40282347e38f;
    mRootNode.mDepth = -1;
    mRootNode.mPartsList.mStartEnd.mNext = &mRootNode.mPartsList.mStartEnd;
    mRootNode.mPartsList.mCount = 0;
    mRootNode.mPartsList.mStartEnd.mPrev = &mRootNode.mPartsList.mStartEnd;
    mRootNode.mChildren[0] = NULL;
    mRootNode.mChildren[1] = NULL;
    mRootNode.mChildren[2] = NULL;
    mRootNode.mChildren[3] = NULL;
    mRootNode.mChildren[4] = NULL;
    mRootNode.mChildren[5] = NULL;
    mRootNode.mChildren[6] = NULL;
    mRootNode.mChildren[7] = NULL;
    mNodeList.mStartEnd.mNext = &mNodeList.mStartEnd;
    mNodeList.mCount = 0;
    mNodeList.mStartEnd.mPrev = &mNodeList.mStartEnd;
    mFreeNodes = NULL;
    mNodeBuffer = NULL;
    mMaxNodeNum = 0;
    mUnplacedList.mStartEnd.mNext = &mUnplacedList.mStartEnd;
    mUnplacedList.mCount = 0;
    mUnplacedList.mStartEnd.mPrev = &mUnplacedList.mStartEnd;
    mMaxDepth = maxDepth;
    mIsInitEnd = false;
    if (maxNodeNum > 0) {
        void* nodes = allocFromHeap(maxNodeNum * 0x54, NULL, 4);
        if (nodes) {
            mFreeNodes = (al::CollisionPartsOctreePoolNode*)nodes;
            if (maxNodeNum - 1 > 0) {
                s32 wordIndex = 0;
                s32 restNum = maxNodeNum - 1;
                do {
                    restNum--;
                    field<s32>(nodes, wordIndex * 4) = (s32)((u8*)nodes + wordIndex * 4 + 0x54);
                    wordIndex += 0x15;
                } while (restNum != 0);
            }
            field<s32>(nodes, maxNodeNum * 84 - 0x54) = 0;
            mNodeBuffer = (al::CollisionPartsOctreePoolNode*)nodes;
            mMaxNodeNum = maxNodeNum;
        }
    }
}

s32 al::checkStrikeSphereForPlayerList(al::SphereHitInfoPool* pool, sead::ListImpl* partsList, const al::SphereCheckInfo& info)
{
    sead::ListNode* next = partsList->mStartEnd.mNext;
    s32 hitNum = 0;
    while ((s32)next != (s32)partsList) {
        al::CollisionParts* parts = (al::CollisionParts*)field<s32>(next, 0x8);
        if (!al::isInvalidParts(parts, (al::CheckInfoBase*)&info) && !al::isOutOfSphere(parts, *info.mPosition, info.mRadius)) {
            hitNum = hitNum + parts->checkStrikeSphereForPlayer(pool, *info.mPosition, info.mTriangleFilter, info.mRadius);
            if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) break;
        }
        next = next->mNext;
    }
    return hitNum;
}

s32 al::CollisionPartsKeeperOctree::checkSphereNode(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, al::CollisionPartsOctreeNode* node, s32 isMovingReaction, void* checkList)
{
    s32 v2 = ((s32 (*)(s32, s32, s32, s32))checkList)((s32)pool, (s32)&node->mPartsList, (s32)&info, isMovingReaction);
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* children = node->mChildren[i];
        if (children && al::isInBox(*info.mPosition, children->mBox, info.mRadius)) v2 = v2 + checkSphereNode(pool, info, children, isMovingReaction, checkList);
    }
    return v2;
}

void al::Triangle::fillData(al::CollisionParts* parts, al::KCPrismData* prism)
{
    mCollisionParts = parts;
    mPrism = prism;
    al::KCollisionServer* collisionServer = parts->mCollisionServer;
    rotateVector(&mNormals[0], &parts->mBaseMtx, &collisionServer->getFaceNormal(prism));
    rotateVector(&mNormals[1], &parts->mBaseMtx, &collisionServer->getEdgeNormal1(prism));
    rotateVector(&mNormals[2], &parts->mBaseMtx, &collisionServer->getEdgeNormal2(prism));
    rotateVector(&mNormals[3], &parts->mBaseMtx, &collisionServer->getEdgeNormal3(prism));
    al::normalize(&mNormals[0]);
    al::normalize(&mNormals[1]);
    al::normalize(&mNormals[2]);
    al::normalize(&mNormals[3]);
    collisionServer->getPosition(&mVertices[0], prism, 0);
    collisionServer->getPosition(&mVertices[1], prism, 1);
    collisionServer->getPosition(&mVertices[2], prism, 2);
    transformVector(&mVertices[0], &parts->mBaseMtx, &mVertices[0]);
    transformVector(&mVertices[1], &parts->mBaseMtx, &mVertices[1]);
    transformVector(&mVertices[2], &parts->mBaseMtx, &mVertices[2]);
}

// Goes down to the smallest box that has the part whole, making boxes that aren't there yet.
void al::CollisionPartsKeeperOctree::placeParts(al::CollisionPartsOctreeNode* node, al::CollisionParts* parts)
{
    sead::Vector3f vector;
    sead::BoundBox3f boundBox3f;
    f32 x7;
    s32 depth = node->mDepth;
    if (depth + 1 < mMaxDepth) {
        f32 m = parts->mBaseMtx.m[1][3];
        f32 x = mBoxSize * 2.0f / (f32)lsl(2, depth + 1);
        f32 m2 = parts->mBaseMtx.m[2][3];
        f32 x2 = (node->mBox.mMin.y + node->mBox.mMax.y) * 0.5f;
        f32 x3 = (node->mBox.mMin.z + node->mBox.mMax.z) * 0.5f;
        f32 x4 = (node->mBox.mMin.x + node->mBox.mMax.x) * 0.5f;
        s32 v = parts->mBaseMtx.m[0][3] > x4 ? 1 : 0;
        s32 v2 = m > x2 ? 1 : 0;
        s32 v3 = m2 > x3 ? 1 : 0;
        s32 v4 = (s32)((u8*)node + v3 * 16 + v2 * 8 + v * 4);
        al::CollisionPartsOctreeNode* collisionPartsOctreeNode = (al::CollisionPartsOctreeNode*)field<s32>(v4, 0x4);
        if (!collisionPartsOctreeNode) {
            f32 x5 = mBoxSize / (f32)lsl(2, node->mDepth) * 0.5f;
            vector.x = x4 + (v != 0 ? x5 : -x5);
            f32 x6 = v2 == 0 ? -x5 : x5;
            if (v3 == 0) x5 = -x5;
            vector.y = x2 + x6;
            x7 = x3 + x5;
        } else {
            f32 x8 = (collisionPartsOctreeNode->mBox.mMin.y + collisionPartsOctreeNode->mBox.mMax.y) * 0.5f;
            x7 = (collisionPartsOctreeNode->mBox.mMin.z + collisionPartsOctreeNode->mBox.mMax.z) * 0.5f;
            vector.x = (collisionPartsOctreeNode->mBox.mMin.x + collisionPartsOctreeNode->mBox.mMax.x) * 0.5f;
            vector.y = x8;
        }
        vector.z = x7;
        f32 x9 = x * 2.0f;
        boundBox3f.mMin.x = 3.40282347e38f;
        boundBox3f.mMin.y = 3.40282347e38f;
        boundBox3f.mMin.z = 3.40282347e38f;
        boundBox3f.mMax.x = -3.40282347e38f;
        boundBox3f.mMax.y = -3.40282347e38f;
        boundBox3f.mMax.z = -3.40282347e38f;
        boundBox3f.set(vector, x9, x9, x9);
        bool v6 = isInsideBox(parts, boundBox3f);
        if (v6) {
            if (collisionPartsOctreeNode) {
                placeParts(collisionPartsOctreeNode, parts);
                return;
            }
            if (mNodeList.mCount < mMaxNodeNum) {
                al::CollisionPartsOctreePoolNode* freeNodes = mFreeNodes;
                if (freeNodes) {
                    mFreeNodes = (al::CollisionPartsOctreePoolNode*)freeNodes->mNode.mParent;
                    freeNodes->mNode.mParent = NULL;
                    freeNodes->mNode.mBox.mMin.x = 3.40282347e38f;
                    freeNodes->mNode.mBox.mMin.y = 3.40282347e38f;
                    freeNodes->mNode.mBox.mMin.z = 3.40282347e38f;
                    freeNodes->mNode.mBox.mMax.x = -3.40282347e38f;
                    freeNodes->mNode.mBox.mMax.y = -3.40282347e38f;
                    freeNodes->mNode.mBox.mMax.z = -3.40282347e38f;
                    freeNodes->mNode.mDepth = -1;
                    freeNodes->mNode.mPartsList.mStartEnd.mNext = &freeNodes->mNode.mPartsList.mStartEnd;
                    freeNodes->mNode.mPartsList.mCount = 0;
                    freeNodes->mNode.mPartsList.mStartEnd.mPrev = &freeNodes->mNode.mPartsList.mStartEnd;
                    freeNodes->mNode.mChildren[0] = NULL;
                    freeNodes->mNode.mChildren[1] = NULL;
                    freeNodes->mNode.mChildren[2] = NULL;
                    freeNodes->mNode.mChildren[3] = NULL;
                    freeNodes->mNode.mChildren[4] = NULL;
                    freeNodes->mNode.mChildren[5] = NULL;
                    freeNodes->mNode.mChildren[6] = NULL;
                    freeNodes->mNode.mChildren[7] = NULL;
                    freeNodes->mListNode.mPrev = NULL;
                    freeNodes->mListNode.mNext = NULL;
                }
                mNodeList.mStartEnd.insertFront(&freeNodes->mListNode);
                mNodeList.mCount++;
                if (freeNodes) {
                    freeNodes->mNode.mParent = node;
                    freeNodes->mNode.mBox.mMin = boundBox3f.mMin;
                    freeNodes->mNode.mBox.mMax = boundBox3f.mMax;
                    freeNodes->mNode.mDepth = node->mDepth + 1;
                    field<s32>(v4, 0x4) = (s32)freeNodes;
                    placeParts(&freeNodes->mNode, parts);
                    return;
                }
            }
        }
    }
    al::addToCollisionPartsList(&node->mPartsList, parts);
}

void al::addToCollisionPartsList(sead::ListImpl* partsList, al::CollisionParts* parts)
{
    sead::ListImpl* list = parts->mList;
    if (list) {
        parts->mList = NULL;
        parts->mListNode.erase();
        list->mCount--;
    }
    parts->mList = partsList;
    partsList->mStartEnd.insertFront(&parts->mListNode);
    partsList->mCount++;
    al::CollisionParts* isValid = (al::CollisionParts*)parts->mIsValid;
    if (!isValid) {
        isValid = parts;
        if (parts->mList) {
            isValid->mList = NULL;
            isValid->mListNode.erase();
            isValid = (al::CollisionParts*)(partsList->mCount - 1);
            partsList->mCount = (s32)isValid;
        }
    }
}

void sead::BoundBox3f::set(const sead::Vector3f& center, f32 width, f32 height, f32 depth)
{
    f32 z = center.z;
    f32 x = center.x;
    f32 x2 = width * 0.5f;
    f32 x3 = height * 0.5f;
    f32 x4 = depth * 0.5f;
    f32 y = center.y;
    mMin.x = x - x2;
    mMin.y = y - x3;
    mMin.z = z - x4;
    mMax.x = x + x2;
    mMax.y = y + x3;
    mMax.z = z + x4;
}

bool al::checkHitSegmentSphere(const sead::Vector3f& center, const sead::Vector3f& start, const sead::Vector3f& end, sead::Vector3f* hitNormal, f32 radius, sead::Vector3f* hitPosition)
{
    s32 b58[14];
    ((sead::Vector3f*)b58)->setSub(center, start);
    ((sead::Vector3f*)((s32)b58 + 0xC))->setSub(end, start);
    f32 x9 = field<f32>(b58, 0xC);
    f32 x10 = field<f32>(b58, 0x10);
    f32 x11 = field<f32>(b58, 0x14);
    f32 x12 = field<f32>(b58, 0x0) * x9 + field<f32>(b58, 0x4) * x10 + field<f32>(b58, 0x8) * x11;
    if (!(x12 < 0.0f)) {
        f32 x13 = x9 * x9 + x10 * x10 + x11 * x11;
        if (!(x13 < x12)) {
            ((sead::Vector3f*)((s32)b58 + 0x1C))->setMul(*(sead::Vector3f*)((s32)b58 + 0xC), x12 / x13);
            ((sead::Vector3f*)((s32)b58 + 0x1C))->setSub(*(sead::Vector3f*)((s32)b58 + 0x1C), *(sead::Vector3f*)b58);
            f32 x21 = field<f32>(b58, 0x1C);
            f32 x22 = field<f32>(b58, 0x20);
            f32 x23 = field<f32>(b58, 0x24);
            if (x21 * x21 + x22 * x22 + x23 * x23 <= radius * radius) {
                field<f32>(b58, 0x28) = -x21;
                field<f32>(b58, 0x2C) = -x22;
                field<f32>(b58, 0x30) = -x23;
                al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 0x28));
                if (hitNormal) {
                    hitNormal->x = field<f32>(b58, 0x28);
                    hitNormal->y = field<f32>(b58, 0x2C);
                    hitNormal->z = field<f32>(b58, 0x30);
                }
                if (!hitPosition) return true;
                hitPosition->setMulAdd(-radius, *(sead::Vector3f*)((s32)b58 + 0x28), center);
                return true;
            }
        } else {
            f32 x31 = end.x - center.x;
            f32 x32 = end.y - center.y;
            f32 x33 = end.z - center.z;
            if (x31 * x31 + x32 * x32 + x33 * x33 < radius * radius) {
                ((sead::Vector3f*)((s32)b58 + 0x1C))->setSub(center, end);
                al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 0x1C));
                if (hitNormal) {
                    hitNormal->x = field<f32>(b58, 0x1C);
                    hitNormal->y = field<f32>(b58, 0x20);
                    hitNormal->z = field<f32>(b58, 0x24);
                }
                if (!hitPosition) return true;
                goto L3F;
            }
        }
    } else {
        f32 x42 = start.x - center.x;
        f32 x43 = start.y - center.y;
        f32 x44 = start.z - center.z;
        if (x42 * x42 + x43 * x43 + x44 * x44 < radius * radius) {
            ((sead::Vector3f*)((s32)b58 + 0x1C))->setSub(center, start);
            al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 0x1C));
            if (hitNormal) {
                hitNormal->x = field<f32>(b58, 0x1C);
                hitNormal->y = field<f32>(b58, 0x20);
                hitNormal->z = field<f32>(b58, 0x24);
            }
            if (!hitPosition) return true;
            goto L3F;
        }
    }
    return false;
L3F:;
    hitPosition->setMulAdd(-radius, *(sead::Vector3f*)((s32)b58 + 0x1C), center);
    return true;
}

bool al::isInBox(const sead::Vector3f& position, const sead::BoundBox3f& box, f32 margin)
{
    s32 v;
    f32 x = position.x;
    if (!(x < box.mMin.x - margin) && !(box.mMax.x + margin < x)) {
        f32 y = position.y;
        if (!(y < box.mMin.y - margin) && !(box.mMax.y + margin < y)) {
            f32 z = position.z;
            if (!(z < box.mMin.z - margin) && !(z > box.mMax.z + margin)) {
                v = 1;
                return v;
            }
        }
    }
    v = 0;
    return v;
}

bool al::isInvalidParts(al::CollisionParts* parts, al::CheckInfoBase* info)
{
    if ((!parts->mSpecialPurpose || info->mPartsFilter || info->mTriangleFilter) && parts->mIsValid) {
        al::CollisionPartsFilterBase* partsFilter = info->mPartsFilter;
        if (!partsFilter || vcall<s32>(partsFilter, 0x0, (s32)parts, (s32)partsFilter) == 0) return false;
    }
    return true;
}

void al::CollisionParts::calcCollidePosition(sead::Vector3f* position, const sead::Vector3f& localPosition, al::KCPrismData* prism, CollisionLocation location)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    if (location != cCollisionLocation_None) {
        if (location == cCollisionLocation_Face || location == cCollisionLocation_Edge1 || location == cCollisionLocation_Edge2 || location == cCollisionLocation_Edge3) {
            mCollisionServer->getPosition(&vector, prism, 0);
            sead::Vector3f* vector3f = &mCollisionServer->getNormal(prism->mFaceNormalIndex);
            vector4.setSub(localPosition, vector);
            position->setMulAdd(-(vector4.z * vector3f->z + (vector4.x * vector3f->x + vector4.y * vector3f->y)), *vector3f, localPosition);
            if (location != cCollisionLocation_Face) {
                vector2 = localPosition;
                if (location == cCollisionLocation_Edge1) {
                    sead::Vector3f* normal2 = &mCollisionServer->getNormal(prism->mEdgeNormal1Index);
                    f32 x8 = normal2->x;
                    y = normal2->y;
                    vector3.z = normal2->z;
                    vector3.x = x8;
                    vector3.y = y;
                    vector2.setSub(vector2, vector);
                } else if (location == cCollisionLocation_Edge2) {
                    sead::Vector3f* normal4 = &mCollisionServer->getNormal(prism->mEdgeNormal2Index);
                    f32 x13 = normal4->x;
                    f32 y2 = normal4->y;
                    vector3.z = normal4->z;
                    vector3.x = x13;
                    vector3.y = y2;
                    vector2.setSub(vector2, vector);
                } else if (location == cCollisionLocation_Edge3) {
                    sead::Vector3f* normal6 = &mCollisionServer->getNormal(prism->mEdgeNormal3Index);
                    vector3.x = normal6->x;
                    vector3.y = normal6->y;
                    vector3.z = normal6->z;
                    mCollisionServer->getPosition(&vector5, prism, 1);
                    vector2.setSub(vector2, vector5);
                }
                position->setMulAdd(-(vector2.z * vector3.z + (vector2.x * vector3.x + vector2.y * vector3.y)), vector3, *position);
            }
        } else {
            if (location == cCollisionLocation_Corner1) {
                mCollisionServer->getPosition(position, prism, 0);
                return;
            }
            if (location == cCollisionLocation_Corner2) {
                mCollisionServer->getPosition(position, prism, 1);
                return;
            }
            if (location == cCollisionLocation_Corner3) mCollisionServer->getPosition(position, prism, 2);
        }
    }
}

s32 al::CollisionParts::checkStrikeArrow(al::ArrowHitInfoPool* pool, const sead::Vector3f& start, const sead::Vector3f& arrow, al::TriangleFilterBase* triangleFilter)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b38[3];
    al::ArrowHitInfo* arrowHitInfo;
    al::KCHitInfo* kCHitInfo;
    f32 x = arrow.x;
    f32 y = arrow.y;
    f32 z = arrow.z;
    transformVector(&vector2, &mBaseInvMtx, (sead::Vector3f*)&start);
    vector4.setAdd(start, arrow);
    vector3 = vector4;
    transformVector(&vector, &mBaseInvMtx, &vector3);
    vector.setSub(vector, vector2);
    s32 v = pool->mMaxHitInfoNum - pool->mHitInfoNum;
    sKCHitInfoBuffer.mCount = 0;
    sKCHitInfoBuffer.mHead = 0;
    field<s32>(b38, 0x0) = 0;
    mCollisionServer->checkArrow(vector2, vector, &sKCHitInfoBuffer, (u32*)b38, v);
    s32 count = sKCHitInfoBuffer.mCount;
    s32 i = 0;
    s32 v3 = i;
    if (count != 0) {
        do {
            if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) {
                arrowHitInfo = NULL;
            } else {
                al::ArrowHitInfo* freeHitInfo = pool->mFreeHitInfo;
                if (freeHitInfo) {
                    pool->mFreeHitInfo = (al::ArrowHitInfo*)freeHitInfo->mTriangle.mCollisionParts;
                    __aeabi_memclr(freeHitInfo, 0x88);
                    new (freeHitInfo) al::SphereHitInfo();
                    arrowHitInfo = freeHitInfo;
                } else {
                    arrowHitInfo = NULL;
                }
                s32 hitInfoNum = pool->mHitInfoNum;
                if (hitInfoNum < pool->mMaxHitInfoNum) {
                    pool->mHitInfos[hitInfoNum] = arrowHitInfo;
                    pool->mHitInfoNum++;
                }
            }
            al::ArrowHitInfo* arrowHitInfo2 = arrowHitInfo;
            if ((u32)sKCHitInfoBuffer.mCount <= (u32)v3) {
                kCHitInfo = NULL;
            } else {
                s32 capacity = sKCHitInfoBuffer.mCapacity;
                al::KCHitInfo* buffer = sKCHitInfoBuffer.mBuffer;
                s32 v7 = sKCHitInfoBuffer.mHead + v3;
                if (capacity <= v7) v7 -= capacity;
                kCHitInfo = &buffer[v7];
            }
            vector5.setMulAdd(kCHitInfo->mDistance, vector, vector2);
            transformVector(&vector5, &mBaseMtx, &vector5);
            arrowHitInfo2->mTriangle.fillData(this, kCHitInfo->mPrism);
            if (!triangleFilter || vcall<s32>(triangleFilter, 0x0, (s32)arrowHitInfo2) == 0) {
                i++;
                arrowHitInfo2->mDistance = kCHitInfo->mDistance * __builtin_sqrtf(x * x + y * y + z * z);
                f32 y2 = vector5.y;
                f32 z2 = vector5.z;
                arrowHitInfo2->mHitPosition.x = vector5.x;
                arrowHitInfo2->mHitPosition.y = y2;
                arrowHitInfo2->mHitPosition.z = z2;
                arrowHitInfo2->mHitLocation = kCHitInfo->mLocation;
            } else {
                s32 hitInfoNum2 = pool->mHitInfoNum;
                s32 v11 = hitInfoNum2 - 1;
                do {
                    al::ArrowHitInfo* hitInfos = pool->mHitInfos[v11];
                    v11++;
                    (f32&)hitInfos->mTriangle.mCollisionParts = flt((s32)pool->mFreeHitInfo);
                    pool->mFreeHitInfo = hitInfos;
                } while (v11 < hitInfoNum2);
                ((sead::PtrArrayImpl*)pool)->erase(hitInfoNum2 - 1, 1);
            }
            v3++;
        } while ((u32)v3 < (u32)count);
    }
    return i;
}

s32 al::CollisionParts::checkStrikeSphere(al::SphereHitInfoPool* pool, const sead::Vector3f& position, s32 isMovingReaction, f32 radius, al::TriangleFilterBase* triangleFilter)
{
    f32 bb8;
    sead::Vector3f vector7;
    s32 stepFilter[3]; // the table, the movement, the caller's filter
    al::SphereInterpolator sphereInterpolator;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v5;
    transformVector(&vector4, &mBaseInvMtx, (sead::Vector3f*)&position);
    f32 x5 = radius * mInvScale;
    if (isMovingReaction != 0 && mFramesSinceMoved == 0) {
        transformVector(&vector2, &mPrevBaseInvMtx, (sead::Vector3f*)&position);
        vector3.setSub(vector4, vector2);
        rotateVector(&vector3, &mBaseMtx, &vector3);
        f32 x18 = x5 * 0.9f;
        if (35.0f < x18) x18 = 35.0f;
        sphereInterpolator.startInterp(vector2, vector4, x5, x5, x18);
        field<s32>(stepFilter, 0x0) = (s32)data_003AEAC4;
        field<s32>(stepFilter, 0x4) = (s32)&vector3;
        field<s32>(stepFilter, 0x8) = (s32)triangleFilter;
        while (bits(sphereInterpolator.mPreviousRate) != 0x3F800000 || bits(sphereInterpolator.mRate) != 0x3F800000) {
            sphereInterpolator.calcInterp(&vector, &bb8, &vector5);
            vector7.x = -vector5.x;
            vector7.y = -vector5.y;
            vector7.z = -vector5.z;
            rotateVector(&vector7, &mBaseMtx, &vector7);
            field<s32>(stepFilter, 0x4) = sphereInterpolator.mRate >= 1.0f ? 0 : (s32)&vector3;
            v5 = checkStrikeSphereCore(pool, position, vector, bb8, vector7, (al::TriangleFilterBase*)stepFilter);
            if (v5 != 0) return v5;
            sphereInterpolator.nextStep();
        }
        return 0;
    }
    vector6.x = 0.0f;
    vector6.y = 0.0f;
    vector6.z = 0.0f;
    v5 = checkStrikeSphereCore(pool, position, vector4, x5, vector6, triangleFilter);
    return v5;
}

s32 al::CollisionParts::checkStrikeSphereCore(al::SphereHitInfoPool* pool, const sead::Vector3f& position, const sead::Vector3f& localPosition, f32 localRadius, const sead::Vector3f& movingReaction, al::TriangleFilterBase* triangleFilter)
{
    s32 b48[4];
    al::KCHitInfo* kCHitInfo;
    al::SphereHitInfo* sphereHitInfo;
    field<f32>(b48, 0xC) = localRadius;
    s32 v = pool->mMaxHitInfoNum - pool->mHitInfoNum;
    sKCHitInfoBuffer.mCount = 0;
    sKCHitInfoBuffer.mHead = 0;
    mCollisionServer->checkSphere(localPosition, v, &sKCHitInfoBuffer, localRadius);
    s32 count = sKCHitInfoBuffer.mCount;
    s32 i = 0;
    s32 v4 = i;
    if (count != 0) {
        do {
            if ((u32)sKCHitInfoBuffer.mCount <= (u32)v4) {
                kCHitInfo = NULL;
            } else {
                s32 capacity = sKCHitInfoBuffer.mCapacity;
                al::KCHitInfo* buffer = sKCHitInfoBuffer.mBuffer;
                s32 v5 = sKCHitInfoBuffer.mHead + v4;
                if (capacity <= v5) v5 -= capacity;
                kCHitInfo = &buffer[v5];
            }
            calcCollidePosition((sead::Vector3f*)b48, localPosition, kCHitInfo->mPrism, kCHitInfo->mLocation);
            if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) {
                sphereHitInfo = NULL;
            } else {
                al::SphereHitInfo* freeHitInfo = pool->mFreeHitInfo;
                if (freeHitInfo) {
                    pool->mFreeHitInfo = (al::SphereHitInfo*)freeHitInfo->mTriangle.mCollisionParts;
                    __aeabi_memclr(freeHitInfo, 0x88);
                    new (freeHitInfo) al::SphereHitInfo();
                    sphereHitInfo = freeHitInfo;
                } else {
                    sphereHitInfo = NULL;
                }
                s32 hitInfoNum = pool->mHitInfoNum;
                if (hitInfoNum < pool->mMaxHitInfoNum) {
                    pool->mHitInfos[hitInfoNum] = sphereHitInfo;
                    pool->mHitInfoNum++;
                }
            }
            al::SphereHitInfo* sphereHitInfo2 = sphereHitInfo;
            sphereHitInfo->mSpherePosition.x = position.x;
            sphereHitInfo->mSpherePosition.y = position.y;
            sphereHitInfo->mSpherePosition.z = position.z;
            transformVector(&sphereHitInfo->mHitPosition, &mBaseMtx, (sead::Vector3f*)b48);
            sphereHitInfo2->mTriangle.fillData(this, kCHitInfo->mPrism);
            if (!triangleFilter || vcall<s32>(triangleFilter, 0x0, (s32)sphereHitInfo2) == 0) {
                sphereHitInfo2->mDepth = kCHitInfo->mDistance * mInvScaleReciprocal;
                sphereHitInfo2->mMovingReaction.x = movingReaction.x;
                sphereHitInfo2->mMovingReaction.y = movingReaction.y;
                sphereHitInfo2->mMovingReaction.z = movingReaction.z;
                sphereHitInfo2->mHitLocation = kCHitInfo->mLocation;
                al::parallelizeVec(&sphereHitInfo2->mMovingReaction, sphereHitInfo2->mTriangle.mNormals[0], sphereHitInfo2->mMovingReaction);
                i++;
            } else {
                s32 hitInfoNum2 = pool->mHitInfoNum;
                s32 v14 = hitInfoNum2 - 1;
                do {
                    al::SphereHitInfo* hitInfos = pool->mHitInfos[v14];
                    v14++;
                    hitInfos->mTriangle.mCollisionParts = (al::CollisionParts*)pool->mFreeHitInfo;
                    pool->mFreeHitInfo = hitInfos;
                } while (v14 < hitInfoNum2);
                ((sead::PtrArrayImpl*)pool)->erase(hitInfoNum2 - 1, 1);
            }
            v4++;
        } while ((u32)v4 < (u32)count);
    }
    return i;
}

s32 al::CollisionParts::checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const sead::Vector3f& position, al::TriangleFilterBase* triangleFilter, f32 radius)
{
    f32 bb8;
    sead::Vector3f vector7;
    s32 stepFilter[3]; // the table, the movement, the caller's filter
    al::SphereInterpolator sphereInterpolator;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v5;
    transformVector(&vector4, &mBaseInvMtx, (sead::Vector3f*)&position);
    f32 invScale = mInvScale;
    if (mFramesSinceMoved == 0) {
        transformVector(&vector3, &mPrevBaseInvMtx, (sead::Vector3f*)&position);
        vector2.setSub(vector4, vector3);
        rotateVector(&vector2, &mBaseMtx, &vector2);
        f32 x17 = 35.0f;
        f32 x18 = radius * invScale * 0.9f;
        if (!(x17 < x18)) x17 = x18;
        sphereInterpolator.startInterp(vector3, vector4, radius * invScale, radius * invScale, x17);
        field<s32>(stepFilter, 0x0) = (s32)data_003AEAC4;
        field<s32>(stepFilter, 0x4) = (s32)&vector2;
        field<s32>(stepFilter, 0x8) = (s32)triangleFilter;
        while (bits(sphereInterpolator.mPreviousRate) != 0x3F800000 || bits(sphereInterpolator.mRate) != 0x3F800000) {
            sphereInterpolator.calcInterp(&vector, &bb8, &vector5);
            vector7.x = -vector5.x;
            vector7.y = -vector5.y;
            vector7.z = -vector5.z;
            rotateVector(&vector7, &mBaseMtx, &vector7);
            field<s32>(stepFilter, 0x4) = 0;
            v5 = checkStrikeSphereForPlayerCore(pool, position, vector, bb8, vector7, (al::TriangleFilterBase*)stepFilter);
            if (v5 != 0) return v5;
            sphereInterpolator.nextStep();
        }
        return 0;
    }
    vector6.x = 0.0f;
    vector6.y = 0.0f;
    vector6.z = 0.0f;
    v5 = checkStrikeSphereForPlayerCore(pool, position, vector4, radius * invScale, vector6, triangleFilter);
    return v5;
}

s32 al::CollisionParts::checkStrikeSphereForPlayerCore(al::SphereHitInfoPool* pool, const sead::Vector3f& position, const sead::Vector3f& localPosition, f32 localRadius, const sead::Vector3f& movingReaction, al::TriangleFilterBase* triangleFilter)
{
    sead::Vector3f hitPosition;
    al::KCHitInfo* kCHitInfo;
    al::SphereHitInfo* sphereHitInfo;
    s32 v = pool->mMaxHitInfoNum - pool->mHitInfoNum;
    sKCHitInfoBuffer.mCount = 0;
    sKCHitInfoBuffer.mHead = 0;
    mCollisionServer->checkSphereForPlayer(localPosition, v, &sKCHitInfoBuffer, localRadius);
    s32 count = sKCHitInfoBuffer.mCount;
    s32 i = 0;
    s32 v4 = i;
    if (count != 0) {
        do {
            if ((u32)sKCHitInfoBuffer.mCount <= (u32)v4) {
                kCHitInfo = NULL;
            } else {
                s32 capacity = sKCHitInfoBuffer.mCapacity;
                al::KCHitInfo* buffer = sKCHitInfoBuffer.mBuffer;
                s32 v5 = sKCHitInfoBuffer.mHead + v4;
                if (capacity <= v5) v5 -= capacity;
                kCHitInfo = &buffer[v5];
            }
            calcCollidePosition(&hitPosition, localPosition, kCHitInfo->mPrism, kCHitInfo->mLocation);
            if (pool->mHitInfoNum >= pool->mMaxHitInfoNum) {
                sphereHitInfo = NULL;
            } else {
                al::SphereHitInfo* freeHitInfo = pool->mFreeHitInfo;
                if (freeHitInfo) {
                    pool->mFreeHitInfo = (al::SphereHitInfo*)freeHitInfo->mTriangle.mCollisionParts;
                    __aeabi_memclr(freeHitInfo, 0x88);
                    new (freeHitInfo) al::SphereHitInfo();
                    sphereHitInfo = freeHitInfo;
                } else {
                    sphereHitInfo = NULL;
                }
                s32 hitInfoNum = pool->mHitInfoNum;
                if (hitInfoNum < pool->mMaxHitInfoNum) {
                    pool->mHitInfos[hitInfoNum] = sphereHitInfo;
                    pool->mHitInfoNum++;
                }
            }
            al::SphereHitInfo* sphereHitInfo2 = sphereHitInfo;
            sphereHitInfo->mSpherePosition.x = position.x;
            sphereHitInfo->mSpherePosition.y = position.y;
            sphereHitInfo->mSpherePosition.z = position.z;
            transformVector(&sphereHitInfo->mHitPosition, &mBaseMtx, &hitPosition);
            sphereHitInfo2->mTriangle.fillData(this, kCHitInfo->mPrism);
            if (!triangleFilter || vcall<s32>(triangleFilter, 0x0, (s32)sphereHitInfo2) == 0) {
                sphereHitInfo2->mDepth = kCHitInfo->mDistance * mInvScaleReciprocal;
                sphereHitInfo2->mMovingReaction.x = movingReaction.x;
                sphereHitInfo2->mMovingReaction.y = movingReaction.y;
                sphereHitInfo2->mMovingReaction.z = movingReaction.z;
                sphereHitInfo2->mHitLocation = kCHitInfo->mLocation;
                al::parallelizeVec(&sphereHitInfo2->mMovingReaction, sphereHitInfo2->mTriangle.mNormals[0], sphereHitInfo2->mMovingReaction);
                i++;
            } else {
                s32 hitInfoNum2 = pool->mHitInfoNum;
                s32 v14 = hitInfoNum2 - 1;
                do {
                    al::SphereHitInfo* hitInfos = pool->mHitInfos[v14];
                    v14++;
                    hitInfos->mTriangle.mCollisionParts = (al::CollisionParts*)pool->mFreeHitInfo;
                    pool->mFreeHitInfo = hitInfos;
                } while (v14 < hitInfoNum2);
                ((sead::PtrArrayImpl*)pool)->erase(hitInfoNum2 - 1, 1);
            }
            v4++;
        } while ((u32)v4 < (u32)count);
    }
    return i;
}

bool al::KCollisionServer::hitArrow(al::KCPrismData* prism, const sead::Vector3f& start, const sead::Vector3f& arrow, f32* rate, CollisionLocation* location)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v4;
    u16 positionIndex = prism->mPositionIndex;
    al::KCPrismHeader* header = mHeader;
    u16 faceNormalIndex = prism->mFaceNormalIndex;
    sead::Vector3f* vector3f = &header->mNormals[faceNormalIndex];
    vector2.setSub(start, header->mPositions[positionIndex]);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    f32 z = vector3f->z;
    f32 x6 = vector2.x * x5 + vector2.y * y + vector2.z * z;
    if (!(x6 <= 0.0f)) {
        f32 x7 = x5 * arrow.x + y * arrow.y + z * arrow.z;
        if (!(x6 + x7 > 0.0f)) {
            f32 x8 = x6 / -x7;
            vector.setMulAdd(x8, arrow, vector2);
            u16 edgeNormal1Index = prism->mEdgeNormal1Index;
            f32 x12 = vector.x;
            f32 y2 = vector.y;
            sead::Vector3f* normals = mHeader->mNormals;
            f32 z2 = vector.z;
            sead::Vector3f* vector3f2 = &normals[edgeNormal1Index];
            s32 v = 0;
            s32 v2 = v;
            s32 v3 = v;
            f32 x13 = x12 * vector3f2->x + y2 * vector3f2->y + z2 * vector3f2->z;
            if (x13 <= 0.01f) {
                if (0.0f <= x13 && x13 <= 0.01f) v = 1;
                u16 edgeNormal2Index = prism->mEdgeNormal2Index;
                sead::Vector3f* vector3f3 = &normals[edgeNormal2Index];
                f32 x14 = x12 * vector3f3->x + y2 * vector3f3->y + z2 * vector3f3->z;
                if (x14 <= 0.01f) {
                    if (0.0f <= x14 && x14 <= 0.01f) v2 = 1;
                    u16 edgeNormal3Index = prism->mEdgeNormal3Index;
                    sead::Vector3f* vector3f4 = &normals[edgeNormal3Index];
                    f32 x15 = x12 * vector3f4->x + y2 * vector3f4->y + z2 * vector3f4->z;
                    if (!(prism->mHeight + 0.01f < x15)) {
                        *rate = x8;
                        if (x15 >= 0.0f && x15 <= 0.01f) v3 = 1;
                        if (v == 0) {
                            if (v2 == 0) {
                                if (v3 == 0) goto L8E;
                                v4 = 4;
                            } else {
                                v4 = v3 != 0 ? 6 : 3;
                            }
                        } else if (v2 == 0) {
                            v4 = v3 != 0 ? 7 : 2;
                        } else {
                            if (v3 != 0) goto L8E;
                            v4 = 5;
                        }
                        *location = (CollisionLocation)v4;
                        return true;
                    L8E:;
                        *location = cCollisionLocation_Face;
                        return true;
                    }
                }
            }
        }
    }
    *location = cCollisionLocation_None;
    return false;
}

// The answer is the nearest triangle.
al::KCPrismData* al::KCollisionServer::checkArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::KCHitInfoBuffer* hitInfos, u32* hitNum, u32 maxHitNum)
{
    s32 bec[38];
    f32 x;
    s32 y;
    s32 z;
    s32 v16;
    s32 v6;
    s32 v7;
    s32 v9;
    f32 x36;
    s32 v10;
    s32 v11;
    u16* p;
    s32 v8;
    u16* p2;
    bool v13;
    f32 x43;
    bool v14;
    f32 x46;
    bool v15;
    f32 x49;
    f32 x53;
    al::KCPrismHeader* header5;
    if (arrow.x != 0.0f || arrow.y != 0.0f || arrow.z != 0.0f) {
        y = bits(arrow.y);
        z = bits(arrow.z);
        x = 0.0f;
        field<s32>(bec, 0x2C) = bits(arrow.x);
        field<s32>(bec, 0x34) = z;
        field<s32>(bec, 0x30) = y;
        al::separateScalarAndDirection((f32*)((s32)bec + 0x5C), (sead::Vector3f*)((s32)bec + 0x2C), *(sead::Vector3f*)((s32)bec + 0x2C));
        bool v3 = al::isNearZero(*(sead::Vector3f*)((s32)bec + 0x2C), 0.001f);
        if (!v3) {
            sead::Vector3f* vector3f = &mHeader->mAreaMin;
            f32 x10 = start.x - vector3f->x;
            f32 x11 = start.z - vector3f->z;
            f32 x12 = start.y - vector3f->y;
            field<f32>(bec, 0x60) = x10;
            field<f32>(bec, 0x64) = x12;
            field<f32>(bec, 0x68) = x11;
            field<s32>(bec, 0x78) = toInt(x10);
            field<s32>(bec, 0x7C) = toInt(x12);
            field<s32>(bec, 0x80) = toInt(x11);
            al::KCPrismHeader* header = mHeader;
            u32 areaMaskX = header->mAreaMaskX;
            if ((s32)(toInt(x10) & areaMaskX) == 0 && (s32)(toInt(x12) & header->mAreaMaskY) == 0 && (s32)(toInt(x11) & header->mAreaMaskZ) == 0) {
                field<f32>(bec, 0x6C) = x10;
                field<f32>(bec, 0x70) = x12;
                field<f32>(bec, 0x74) = x11;
            } else {
                f32 x13 = (f32)(u32)~areaMaskX;
                f32 x14 = (f32)(u32)~header->mAreaMaskY;
                f32 x15 = (f32)(u32)~header->mAreaMaskZ;
                f32 x16 = field<f32>(bec, 0x2C);
                if (x16 != 0.0f) {
                    if (x16 > 0.0f) x13 = 0.0f;
                    x = (x13 - x10) / x16;
                    if (x >= 0.0f && x <= field<f32>(bec, 0x5C)) {
                        ((sead::Vector3f*)((s32)bec + 0x6C))->setMulAdd(x, *(sead::Vector3f*)((s32)bec + 0x2C), *(sead::Vector3f*)((s32)bec + 0x60));
                        field<s32>(bec, 0x78) = toInt(field<f32>(bec, 0x6C));
                        field<s32>(bec, 0x7C) = toInt(field<f32>(bec, 0x70));
                        f32 x20 = flt(toInt(field<f32>(bec, 0x74)));
                        field<f32>(bec, 0x80) = x20;
                        al::KCPrismHeader* header2 = mHeader;
                        if ((s32)(field<s32>(bec, 0x78) & header2->mAreaMaskX) == 0 && (s32)(field<s32>(bec, 0x7C) & header2->mAreaMaskY) == 0 && (s32)(header2->mAreaMaskZ & bits(x20)) == 0) goto LDA;
                    }
                }
                f32 x21 = field<f32>(bec, 0x30);
                if (x21 != 0.0f) {
                    f32 x22 = field<f32>(bec, 0x64);
                    if (x21 > 0.0f) x14 = 0.0f;
                    x = (x14 - x22) / x21;
                    if (x >= 0.0f && x <= field<f32>(bec, 0x5C)) {
                        ((sead::Vector3f*)((s32)bec + 0x6C))->setMulAdd(x, *(sead::Vector3f*)((s32)bec + 0x2C), *(sead::Vector3f*)((s32)bec + 0x60));
                        field<s32>(bec, 0x78) = toInt(field<f32>(bec, 0x6C));
                        field<s32>(bec, 0x7C) = toInt(field<f32>(bec, 0x70));
                        f32 x26 = flt(toInt(field<f32>(bec, 0x74)));
                        field<f32>(bec, 0x80) = x26;
                        al::KCPrismHeader* header3 = mHeader;
                        if ((s32)(field<s32>(bec, 0x78) & header3->mAreaMaskX) == 0 && (s32)(field<s32>(bec, 0x7C) & header3->mAreaMaskY) == 0 && (s32)(header3->mAreaMaskZ & bits(x26)) == 0) goto LDA;
                    }
                }
                f32 x27 = field<f32>(bec, 0x34);
                if (x27 == 0.0f) goto LD3;
                f32 x28 = field<f32>(bec, 0x68);
                if (x27 > 0.0f) x15 = 0.0f;
                x = (x15 - x28) / x27;
                if (!(x >= 0.0f) || !(x <= field<f32>(bec, 0x5C))) goto LD3;
                ((sead::Vector3f*)((s32)bec + 0x6C))->setMulAdd(x, *(sead::Vector3f*)((s32)bec + 0x2C), *(sead::Vector3f*)((s32)bec + 0x60));
                field<s32>(bec, 0x78) = toInt(field<f32>(bec, 0x6C));
                field<s32>(bec, 0x7C) = toInt(field<f32>(bec, 0x70));
                f32 x32 = flt(toInt(field<f32>(bec, 0x74)));
                field<f32>(bec, 0x80) = x32;
                al::KCPrismHeader* header4 = mHeader;
                if ((s32)(field<s32>(bec, 0x78) & header4->mAreaMaskX) != 0 || (s32)(field<s32>(bec, 0x7C) & header4->mAreaMaskY) != 0 || (s32)(header4->mAreaMaskZ & bits(x32)) != 0) goto LD3;
            }
        LDA:;
            s32 i = 0;
            f32 x33 = field<f32>(bec, 0x2C);
            field<s32>(bec, 0xC) = x33 < 0.0f ? -1 : 1;
            f32 x34 = field<f32>(bec, 0x30);
            s32 v4 = x33 < 0.0f ? (s32)bec + 0x54 : (s32)bec + 64;
            field<s32>(bec, 0x10) = x34 < 0.0f ? -1 : 1;
            f32 x35 = field<f32>(bec, 0x34);
            s32 v5 = x34 < 0.0f ? (s32)bec + 0x58 : (s32)bec + 0x44;
            field<s32>(bec, 0x4C) = i;
            if (x35 < 0.0f) {
                v6 = (s32)bec + 0x84;
                v7 = -1;
            } else {
                v6 = (s32)bec + 0x48;
                v7 = 1;
            }
            field<s32>(bec, 0x14) = v7;
            field<s32>(bec, 0x18) = v6;
            for (;;) {
                p = searchBlock((s32*)((s32)bec + 0x3C), *(sead::Vector3u*)((s32)bec + 0x78));
                v8 = lsl(1, field<s32>(bec, 0x3C));
                v9 = field<s32>(bec, 0x78) & v8 - 1;
                field<s32>(bec, 0x40) = v8 - v9;
                x36 = 1.0f;
                v10 = field<s32>(bec, 0x7C) & v8 - 1;
                field<s32>(bec, 0x44) = v8 - v10;
                v11 = v8 - 1 & field<s32>(bec, 0x80);
                field<s32>(bec, 0x48) = v8 - v11;
                field<s32>(bec, 0x54) = -v9;
                field<s32>(bec, 0x58) = -v10;
                field<s32>(bec, 0x84) = -v11;
                if (field<s32>(v4, 0x0) == 0) field<s32>(v4, 0x0) = field<s32>(bec, 0xC);
                if (field<s32>(v5, 0x0) == 0) field<s32>(v5, 0x0) = field<s32>(bec, 0x10);
                if (field<s32>(field<s32>(bec, 0x18), 0x0) == 0) field<s32>(field<s32>(bec, 0x18), 0x0) = field<s32>(bec, 0x14);
                field<f32>(bec, 0x0) = 0.0f;
                field<u8>(bec, 0x4) = 0;
                p2 = &p[1];
                if (p[1] != 0) {
                    for (;;) {
                        al::KCPrismData* kCPrismData = &mHeader->mPrisms[*p2];
                        if (!(kCPrismData->mHeight <= 0.0f) && hitArrow(kCPrismData, start, arrow, (f32*)bec, (CollisionLocation*)((s32)bec + 4))) {
                            if (!hitInfos) {
                                f32 x37 = field<f32>(bec, 0x0);
                                if (x37 < x36) {
                                    x36 = x37;
                                    field<s32>(bec, 0x4C) = (s32)kCPrismData;
                                }
                            } else {
                                s32 count = hitInfos->mCount;
                                s32 capacity = hitInfos->mCapacity;
                                if (capacity > count) {
                                    hitInfos->mCount = count + 1;
                                    s32 v12 = count + hitInfos->mHead;
                                    if (capacity <= v12) v12 -= capacity;
                                    al::KCHitInfo* kCHitInfo = &hitInfos->mBuffer[v12];
                                    f32 x38 = field<f32>(bec, 0x0);
                                    f32 x39 = field<f32>(bec, 0x4);
                                    kCHitInfo->mPrism = kCPrismData;
                                    kCHitInfo->mDistance = x38;
                                    field<f32>(kCHitInfo, 0x8) = x39;
                                }
                                i++;
                                f32 x40 = field<f32>(bec, 0x0);
                                if (x40 < x36) {
                                    x36 = x40;
                                    field<s32>(bec, 0x4C) = (s32)kCPrismData;
                                }
                                if (i == (s32)maxHitNum) break;
                            }
                        }
                        u16 p22 = p2[1];
                        p2 = &p2[1];
                        if (p22 == 0) goto L167;
                    }
                    if (!hitNum) goto L1B9;
                    goto L15B;
                }
            L167:;
                if (!hitInfos && field<s32>(bec, 0x4C) != 0) break;
                v13 = al::isNearZero(field<f32>(bec, 0x2C), 0.001f);
                x43 = v13 ? 1000000000.0f : (f32)field<s32>(v4, 0x0) / field<f32>(bec, 0x2C);
                v14 = al::isNearZero(field<f32>(bec, 0x30), 0.001f);
                x46 = v14 ? 1000000000.0f : (f32)field<s32>(v5, 0x0) / field<f32>(bec, 0x30);
                v15 = al::isNearZero(field<f32>(bec, 0x34), 0.001f);
                x49 = v15 ? 1000000000.0f : (f32)field<s32>(field<s32>(bec, 0x18), 0x0) / field<f32>(bec, 0x34);
                if (x43 > x46) x43 = x46;
                if (x43 > x49) x43 = x49;
                if (field<f32>(bec, 0x5C) - x <= x43) break;
                ((sead::Vector3f*)((s32)bec + 0x6C))->setMulAdd(x43, *(sead::Vector3f*)((s32)bec + 0x2C), *(sead::Vector3f*)((s32)bec + 0x6C));
                x += x43;
                field<s32>(bec, 0x78) = toInt(field<f32>(bec, 0x6C));
                field<s32>(bec, 0x7C) = toInt(field<f32>(bec, 0x70));
                x53 = flt(toInt(field<f32>(bec, 0x74)));
                field<f32>(bec, 0x80) = x53;
                header5 = mHeader;
                if ((s32)(field<s32>(bec, 0x78) & header5->mAreaMaskX) == 0 && (s32)(field<s32>(bec, 0x7C) & header5->mAreaMaskY) == 0 && (s32)(header5->mAreaMaskZ & bits(x53)) == 0 && x < field<f32>(bec, 0x5C)) continue;
                break;
            L15B:;
                *hitNum = i;
            L1B9:;
                v16 = field<s32>(bec, 0x4C);
                return (al::KCPrismData*)v16;
            }
            if (hitNum) goto L15B;
            goto L1B9;
        }
    }
LD3:;
    v16 = 0;
    return (al::KCPrismData*)v16;
}

bool al::CollisionPartsKeeperOctree::isInsideBox(al::CollisionParts* parts, const sead::BoundBox3f& box)
{
    f32 boundingRadius = parts->mBoundingRadius;
    f32 m = parts->mBaseMtx.m[0][3];
    f32 m2 = parts->mBaseMtx.m[1][3];
    f32 m3 = parts->mBaseMtx.m[2][3];
    return !(m - boundingRadius < box.mMin.x) && !(box.mMax.x < m + boundingRadius) && !(m2 - boundingRadius < box.mMin.y) && !(box.mMax.y < m2 + boundingRadius) && !(m3 - boundingRadius < box.mMin.z) && !(box.mMax.z < m3 + boundingRadius) ? 1 : 0;
}

s32 al::CollisionPartsKeeperOctree::checkStrikeSphere(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info, bool isMovingReaction)
{
    s32 hitNum = al::checkStrikeSphereList(pool, &mRootNode.mPartsList, info, isMovingReaction);
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* child = mRootNode.mChildren[i];
        if (child != NULL && al::isInBox(*info.mPosition, child->mBox, info.mRadius)) {
            hitNum += checkSphereNode(pool, info, child, isMovingReaction, (void*)&al::checkStrikeSphereList);
        }
    }
    return hitNum;
}

s32 al::CollisionPartsKeeperOctree::checkStrikeArrow(al::ArrowHitInfoPool* pool, const al::ArrowCheckInfo& info)
{
    return checkStrikeArrowNode(pool, info, &mRootNode);
}

// The box and all smaller ones inside that the arrow may touch.
s32 al::CollisionPartsKeeperOctree::checkStrikeArrowNode(al::ArrowHitInfoPool* pool, const al::ArrowCheckInfo& info, al::CollisionPartsOctreeNode* node)
{
    s32 v2 = al::checkStrikeArrowList(pool, &node->mPartsList, info);
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* children = node->mChildren[i];
        if (children) {
            f32 x5 = info.mBox.mMax.x;
            f32 x6 = children->mBox.mMin.x;
            if (info.mBox.mMin.x <= children->mBox.mMax.x && x5 >= x6) {
                f32 y = info.mBox.mMax.y;
                f32 y2 = children->mBox.mMin.y;
                if (info.mBox.mMin.y <= children->mBox.mMax.y && y >= y2) {
                    f32 z = info.mBox.mMax.z;
                    f32 z2 = children->mBox.mMin.z;
                    if (info.mBox.mMin.z <= children->mBox.mMax.z && z >= z2) v2 = v2 + checkStrikeArrowNode(pool, info, children);
                }
            }
        }
    }
    return v2;
}

s32 al::CollisionPartsKeeperOctree::checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const al::SphereCheckInfo& info)
{
    s32 v2 = al::checkStrikeSphereForPlayerList(pool, &mRootNode.mPartsList, info);
    for (s32 i = 0; i < 8; i++) {
        al::CollisionPartsOctreeNode* children = mRootNode.mChildren[i];
        if (children && al::isInBox(*info.mPosition, children->mBox, info.mRadius)) v2 = v2 + checkSphereNode(pool, info, children, 0, (void*)&al::checkStrikeSphereForPlayerList);
    }
    return v2;
}
