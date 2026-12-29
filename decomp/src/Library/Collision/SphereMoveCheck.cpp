#include "Library/Collision/SphereMoveCheck.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/AlSphereInterpolator.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/Collision/SphereMoveHitInfoSort.hpp"
#include "Library/Collision/SphereMoveTriangleFilter.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

extern u8 data_00424B18[];

// Moves a sphere step by step and collects the triangles that it runs into, the nearest one first. Returns their number.
s32 al::checkStrikeSphereMove(al::SphereMoveHitInfo* hitInfos, s32 maxHitInfoNum, const sead::Vector3f& position, const sead::Vector3f& moveVec, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius)
{
    s32 work[100];
    s32 otherPrismRing;
    void* otherPrism;
    s32 otherPrismIndex;
    s32 edgeIndex;
    s32 edgeNum;
    s32 hitPrismRing;
    s32 hitPrismCapacity;
    void* hitPrism;
    s32 hitPrismIndex;
    s32 j;
    bool isLessNext;
    s32 insertEnd;
    s32 i = 0;
    field<f32>(work, 0x188) = radius;
    f32 stepLength = radius;
    sSphereMoveTriangleFilter.mHitPrismNum = 0;
    sSphereMoveTriangleFilter.mFirstHitPrismIndex = 0;
    sSphereMoveTriangleFilter.mFilter = triangleFilter;
    field<f32>(work, 0x0) = 0.0f;
    field<f32>(work, 0x4) = 0.0f;
    field<f32>(work, 0x8) = 0.0f;
    field<f32>(work, 0xC) = 0.0f;
    field<f32>(work, 0x10) = 0.0f;
    field<f32>(work, 0x14) = 0.0f;
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x1C) = 0.0f;
    if (35.0f < radius) stepLength = 35.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x28) = 0.0f;
    ((sead::Vector3f*)((s32)work + 0x2C))->setAdd(position, moveVec);
    copy<3>((void*)((s32)work + 0x104), (void*)((s32)work + 0x2C));
    ((al::SphereInterpolator*)work)->startInterp(position, *(sead::Vector3f*)((s32)work + 0x104), radius, radius, stepLength);
    ((al::SphereInterpolator*)work)->nextStep();
    if (field<s32>(work, 0x28) != 0x3F800000 || field<s32>(work, 0x24) != 0x3F800000) {
        f32 backScale = 1.0f;
        do {
            field<f32>(work, 0x110) = 0.0f;
            f32 checkScale = backScale;
            field<f32>(work, 0x114) = 0.0f;
            field<f32>(work, 0x118) = 0.0f;
            field<f32>(work, 0x58) = checkScale;
            ((al::SphereInterpolator*)work)->calcInterp((sead::Vector3f*)((s32)work + 0x110), (f32*)((s32)work + 0x58), NULL);
            f32 checkRadius = field<f32>(work, 0x58);
            al::LiveActorKit* liveActorKit = al::getLiveActorKit();
            al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
            collisionDirector->mPartsFilter = partsFilter;
            collisionDirector->mTriangleFilter = (al::TriangleFilterBase*)&sSphereMoveTriangleFilter;
            s32 strikeNum = collisionDirector->checkStrikeSphere(*(sead::Vector3f*)((s32)work + 0x110), true, checkRadius);
            if (strikeNum != 0) {
                backScale = checkScale;
            } else if (strikeNum == 0) {
                goto L2CB;
            }
            j = 0;
            if (strikeNum != 0) {
                while (maxHitInfoNum > i) {
                    al::LiveActorKit* strikeActorKit = al::getLiveActorKit();
                    al::SphereHitInfo* strikeSphereInfo = strikeActorKit->mCollisionDirector->getStrikeSphereInfo(j);
                    f32 depth = strikeSphereInfo->mDepth;
                    f32 backRate = 0.0f;
                    if (!(backRate <= strikeSphereInfo->mTriangle.mNormals[0].x * moveVec.x + strikeSphereInfo->mTriangle.mNormals[0].y * moveVec.y + strikeSphereInfo->mTriangle.mNormals[0].z * moveVec.z)) {
                        bool isHitFace = strikeSphereInfo->isCollisionAtFace();
                        if (isHitFace) {
                            f32 normalSpeed = strikeSphereInfo->mTriangle.mNormals[0].x * moveVec.x + strikeSphereInfo->mTriangle.mNormals[0].y * moveVec.y + strikeSphereInfo->mTriangle.mNormals[0].z * moveVec.z;
                            if (!(normalSpeed > backRate)) normalSpeed = -normalSpeed;
                            f32 faceBackRate = depth / normalSpeed;
                            ((sead::Vector3f*)((s32)work + 0xD4))->setMul(moveVec, -faceBackRate);
                            f32 backMoveY = field<f32>(work, 0xD8);
                            f32 backMoveZ = field<f32>(work, 0xDC);
                            field<f32>(work, 0x94) = field<f32>(work, 0xD4);
                            field<f32>(work, 0x98) = backMoveY;
                            field<f32>(work, 0x9C) = backMoveZ;
                            al::verticalizeVec((sead::Vector3f*)((s32)work + 0xC8), strikeSphereInfo->mTriangle.mNormals[0], *(sead::Vector3f*)((s32)work + 0x94));
                            ((sead::Vector3f*)((s32)work + 0xE0))->setAdd(strikeSphereInfo->mHitPosition, *(sead::Vector3f*)((s32)work + 0xC8));
                            f32 facePosX = field<f32>(work, 0xE0);
                            f32 facePosY = field<f32>(work, 0xE4);
                            f32 facePosZ = field<f32>(work, 0xE8);
                            field<s32>(work, 0x30) = (s32)work + 64;
                            field<f32>(work, 0x40) = facePosX;
                            field<f32>(work, 0x44) = facePosY;
                            field<f32>(work, 0x48) = facePosZ;
                            sead::Vector3f* vertex0 = &strikeSphereInfo->mTriangle.getVertex(0);
                            ((sead::Vector3f*)((s32)work + 0xA0))->setSub(*(sead::Vector3f*)field<s32>(work, 0x30), *vertex0);
                            f32 fromVertex0X = field<f32>(work, 0xA0);
                            f32 fromVertex0Y = field<f32>(work, 0xA4);
                            f32 fromVertex0Z = field<f32>(work, 0xA8);
                            field<s32>(work, 0x30) = (s32)work + 64;
                            sead::Vector3f* vertex1 = &strikeSphereInfo->mTriangle.getVertex(1);
                            ((sead::Vector3f*)((s32)work + 0xB8))->setSub(*(sead::Vector3f*)field<s32>(work, 0x30), *vertex1);
                            f32 fromVertex1X = field<f32>(work, 0xB8);
                            f32 fromVertex1Y = field<f32>(work, 0xBC);
                            f32 fromVertex1Z = field<f32>(work, 0xC0);
                            field<s32>(work, 0x38) = (s32)work + 64;
                            sead::Vector3f* vertex2_ = &strikeSphereInfo->mTriangle.getVertex(2);
                            ((sead::Vector3f*)((s32)work + 0xEC))->setSub(*(sead::Vector3f*)field<s32>(work, 0x38), *vertex2_);
                            f32 fromVertex2X = field<f32>(work, 0xEC);
                            f32 fromVertex2Y = field<f32>(work, 0xF0);
                            f32 fromVertex2Z = field<f32>(work, 0xF4);
                            sead::Vector3f* edgeNormal0 = &strikeSphereInfo->mTriangle.getEdgeNormal(0);
                            field<s32>(work, 0x34) = edgeNormal0->x * fromVertex0X + edgeNormal0->y * fromVertex0Y + edgeNormal0->z * fromVertex0Z > backRate ? 1 : 0;
                            sead::Vector3f* edgeNormal1 = &strikeSphereInfo->mTriangle.getEdgeNormal(1);
                            field<s32>(work, 0x30) = edgeNormal1->x * fromVertex1X + edgeNormal1->y * fromVertex1Y + edgeNormal1->z * fromVertex1Z > backRate ? 1 : 0;
                            sead::Vector3f* edgeNormal2_ = &strikeSphereInfo->mTriangle.getEdgeNormal(2);
                            s32 isOutsideEdge01 = field<s32>(work, 0x34) | field<s32>(work, 0x30);
                            s32 isOutsideEdge2 = edgeNormal2_->x * fromVertex2X + edgeNormal2_->y * fromVertex2Y + edgeNormal2_->z * fromVertex2Z > backRate ? 1 : 0;
                            if ((isOutsideEdge2 | isOutsideEdge01) == 0) {
                                s32 faceOffset = i * 9;
                                s32 faceHitInfo = (s32)((u8*)hitInfos + faceOffset * 12);
                                i++;
                                field<f32>(faceHitInfo, 0x0) = field<f32>(work, 0x24) - faceBackRate;
                                copy<3>((void*)(faceHitInfo + 4), (void*)((s32)work + 64));
                                field<s32>(faceHitInfo, 0x10) = (s32)strikeSphereInfo->mTriangle.mCollisionParts;
                                field<s32>(faceHitInfo, 0x14) = (s32)strikeSphereInfo->mTriangle.mPrism;
                                field<s32>(faceHitInfo, 0x18) = bits(strikeSphereInfo->mTriangle.mNormals[0].x);
                                field<s32>(faceHitInfo, 0x1C) = bits(strikeSphereInfo->mTriangle.mNormals[0].y);
                                field<s32>(faceHitInfo, 0x20) = bits(strikeSphereInfo->mTriangle.mNormals[0].z);
                                field<s32>(work, 0x38) = faceHitInfo + 0x1C;
                                field<s32>(work, 0x50) = (s32)&strikeSphereInfo->mTriangle.mNormals[1].y;
                                f32 x78 = strikeSphereInfo->mTriangle.mNormals[1].x;
                                field<s32>(work, 0x4C) = faceHitInfo + 0x28;
                                field<f32>(faceHitInfo, 0x24) = x78;
                                field<f32>(faceHitInfo, 0x28) = strikeSphereInfo->mTriangle.mNormals[1].y;
                                field<s32>(faceHitInfo, 0x2C) = bits(strikeSphereInfo->mTriangle.mNormals[1].z);
                                field<s32>(faceHitInfo, 0x30) = bits(strikeSphereInfo->mTriangle.mNormals[2].x);
                                field<s32>(faceHitInfo, 0x34) = bits(strikeSphereInfo->mTriangle.mNormals[2].y);
                                field<s32>(faceHitInfo, 0x38) = bits(strikeSphereInfo->mTriangle.mNormals[2].z);
                                field<s32>(faceHitInfo, 0x3C) = bits(strikeSphereInfo->mTriangle.mNormals[3].x);
                                field<s32>(faceHitInfo, 0x40) = bits(strikeSphereInfo->mTriangle.mNormals[3].y);
                                field<s32>(faceHitInfo, 0x44) = bits(strikeSphereInfo->mTriangle.mNormals[3].z);
                                field<s32>(faceHitInfo, 0x48) = bits(strikeSphereInfo->mTriangle.mVertices[0].x);
                                field<s32>(faceHitInfo, 0x4C) = bits(strikeSphereInfo->mTriangle.mVertices[0].y);
                                field<s32>(faceHitInfo, 0x50) = bits(strikeSphereInfo->mTriangle.mVertices[0].z);
                                s32 v21 = field<s32>(work, 0x38);
                                field<s32>(v21, 0x38) = bits(strikeSphereInfo->mTriangle.mVertices[1].x);
                                field<s32>(v21, 0x3C) = bits(strikeSphereInfo->mTriangle.mVertices[1].y);
                                s32 v22 = field<s32>(work, 0x50);
                                field<s32>(v21, 0x40) = bits(strikeSphereInfo->mTriangle.mVertices[1].z);
                                s32 v23 = field<s32>(work, 0x4C);
                                field<s32>(v23, 0x38) = field<s32>(v22, 0x38);
                                field<s32>(v23, 0x3C) = field<s32>(v22, 0x3C);
                                field<s32>(v23, 0x40) = field<s32>(v22, 0x40);
                                hitPrismRing = (s32)data_00424B18;
                                s32 facePrismNum = field<s32>(hitPrismRing, 0xC);
                                hitPrismCapacity = field<s32>(hitPrismRing, 0x4);
                                hitPrism = strikeSphereInfo->mTriangle.mPrism;
                                if (facePrismNum >= hitPrismCapacity) goto L2C8;
                                field<s32>(hitPrismRing, 0xC) = facePrismNum + 1;
                                hitPrismIndex = field<s32>(hitPrismRing, 0x8) + facePrismNum;
                                if (hitPrismIndex < hitPrismCapacity) goto L2C6;
                            } else {
                                ((sead::Vector3f*)((s32)work + 0xF8))->setSub(*(sead::Vector3f*)((s32)work + 64), strikeSphereInfo->mHitPosition);
                                s32 hitDiffX = field<s32>(work, 0xF8);
                                s32 hitDiffY = field<s32>(work, 0xFC);
                                s32 hitDiffZ = field<s32>(work, 0x100);
                                field<s32>(work, 0x5C) = 0;
                                field<s32>(work, 0x30) = hitDiffX;
                                field<s32>(work, 0x34) = hitDiffY;
                                field<s32>(work, 0x38) = hitDiffZ;
                                sead::Vector3f* firstEdgeNormal = &strikeSphereInfo->mTriangle.getEdgeNormal(0);
                                if (firstEdgeNormal->x * field<f32>(work, 0x30) + firstEdgeNormal->y * field<f32>(work, 0x34) + firstEdgeNormal->z * field<f32>(work, 0x38) > backRate) {
                                    field<s32>(work, 0x5C) = 1;
                                    sead::Vector3f* secondEdgeNormal = &strikeSphereInfo->mTriangle.getEdgeNormal(1);
                                    if (secondEdgeNormal->x * field<f32>(work, 0x30) + secondEdgeNormal->y * field<f32>(work, 0x34) + secondEdgeNormal->z * field<f32>(work, 0x38) > backRate) field<s32>(work, 0x5C) = 2;
                                }
                                s32 vertexIndex = modi(field<s32>(work, 0x5C) + 4, 3);
                                field<s32>(work, 0x3C) = vertexIndex;
                                ((sead::Vector3f*)((s32)work + 0x11C))->setSub(strikeSphereInfo->mTriangle.getVertex(vertexIndex), strikeSphereInfo->mHitPosition);
                                copy<3>((void*)((s32)work + 0x7C), (void*)((s32)work + 0x11C));
                                crossProduct((sead::Vector3f*)((s32)work + 0xAC), (sead::Vector3f*)((s32)work + 0x7C), (sead::Vector3f*)((s32)work + 0x30));
                                s32 edgeVertexIndex = field<s32>(work, 0x3C);
                                if (strikeSphereInfo->mTriangle.mNormals[0].x * field<f32>(work, 0xAC) + strikeSphereInfo->mTriangle.mNormals[0].y * field<f32>(work, 0xB0) + strikeSphereInfo->mTriangle.mNormals[0].z * field<f32>(work, 0xB4) > backRate) {
                                    edgeIndex = edgeVertexIndex + 4;
                                    edgeNum = 3;
                                } else {
                                    edgeNum = 3;
                                    edgeIndex = edgeVertexIndex + 3;
                                }
                                sead::Vector3f* hitEdgeNormal = &strikeSphereInfo->mTriangle.getEdgeNormal(modi(edgeIndex, edgeNum));
                                f32 hitEdgeNormalX = hitEdgeNormal->x;
                                f32 hitEdgeNormalY = hitEdgeNormal->y;
                                f32 hitEdgeNormalZ = hitEdgeNormal->z;
                                ((sead::Vector3f*)((s32)work + 0x5C))->setMul(*(sead::Vector3f*)((s32)work + 0x30), (field<f32>(work, 0x7C) * hitEdgeNormalX + field<f32>(work, 0x80) * hitEdgeNormalY + field<f32>(work, 0x84) * hitEdgeNormalZ) / (field<f32>(work, 0x30) * hitEdgeNormalX + field<f32>(work, 0x34) * hitEdgeNormalY + field<f32>(work, 0x38) * hitEdgeNormalZ));
                                copy<3>((void*)((s32)work + 0x68), (void*)((s32)work + 0x5C));
                                ((sead::Vector3f*)((s32)work + 0x128))->setAdd(strikeSphereInfo->mHitPosition, *(sead::Vector3f*)((s32)work + 0x68));
                                copy<3>((void*)((s32)work + 0x4C), (void*)((s32)work + 0x128));
                                f32 edgeRadius = field<f32>(work, 0x58);
                                ((sead::Vector3f*)((s32)work + 0x5C))->setSub(*(sead::Vector3f*)((s32)work + 0x4C), *(sead::Vector3f*)((s32)work + 0x110));
                                f32 edgeMoveX = moveVec.x;
                                f32 edgeDiffX = field<f32>(work, 0x5C);
                                f32 edgeDiffY = field<f32>(work, 0x60);
                                f32 edgeMoveY = moveVec.y;
                                f32 edgeDiffZ = field<f32>(work, 0x64);
                                f32 edgeMoveZ = moveVec.z;
                                f32 edgeQuadA = edgeMoveX * edgeMoveX + edgeMoveY * edgeMoveY + edgeMoveZ * edgeMoveZ;
                                f32 edgeQuadB = (edgeDiffX * edgeMoveX + edgeDiffY * edgeMoveY + edgeDiffZ * edgeMoveZ) * 2.0f;
                                f32 edgeQuadC = edgeDiffX * edgeDiffX + edgeDiffY * edgeDiffY + edgeDiffZ * edgeDiffZ - edgeRadius * edgeRadius;
                                f32 edgeDiscriminant = edgeQuadB * edgeQuadB - edgeQuadA * 4.0f * edgeQuadC;
                                if (!(edgeDiscriminant < backRate)) {
                                    f32 zero_ = backRate;
                                    backRate = (edgeQuadB > zero_ ? -edgeQuadB - __builtin_sqrtf(edgeDiscriminant) : __builtin_sqrtf(edgeDiscriminant) - edgeQuadB) * 0.5f * (backScale / edgeQuadA);
                                    if (backRate < zero_) backRate = edgeQuadC / (edgeQuadA * backRate);
                                }
                                s32 edgeOffset = i * 9;
                                s32 edgeHitInfo = (s32)((u8*)hitInfos + edgeOffset * 12);
                                i++;
                                field<f32>(edgeHitInfo, 0x0) = field<f32>(work, 0x24) - backRate;
                                copy<3>((void*)(edgeHitInfo + 4), (void*)((s32)work + 0x4C));
                                field<s32>(edgeHitInfo, 0x10) = (s32)strikeSphereInfo->mTriangle.mCollisionParts;
                                field<s32>(edgeHitInfo, 0x14) = (s32)strikeSphereInfo->mTriangle.mPrism;
                                field<s32>(edgeHitInfo, 0x18) = bits(strikeSphereInfo->mTriangle.mNormals[0].x);
                                field<s32>(edgeHitInfo, 0x1C) = bits(strikeSphereInfo->mTriangle.mNormals[0].y);
                                field<s32>(edgeHitInfo, 0x20) = bits(strikeSphereInfo->mTriangle.mNormals[0].z);
                                field<s32>(work, 0x64) = (s32)&strikeSphereInfo->mTriangle.mNormals[0].y;
                                field<s32>(work, 0x8C) = (s32)&strikeSphereInfo->mTriangle.mNormals[1].y;
                                f32 x113 = strikeSphereInfo->mTriangle.mNormals[1].x;
                                field<s32>(work, 0x74) = edgeHitInfo + 0x28;
                                field<f32>(edgeHitInfo, 0x24) = x113;
                                field<f32>(edgeHitInfo, 0x28) = strikeSphereInfo->mTriangle.mNormals[1].y;
                                field<s32>(edgeHitInfo, 0x2C) = bits(strikeSphereInfo->mTriangle.mNormals[1].z);
                                field<s32>(edgeHitInfo, 0x30) = bits(strikeSphereInfo->mTriangle.mNormals[2].x);
                                field<s32>(edgeHitInfo, 0x34) = bits(strikeSphereInfo->mTriangle.mNormals[2].y);
                                field<s32>(edgeHitInfo, 0x38) = bits(strikeSphereInfo->mTriangle.mNormals[2].z);
                                field<s32>(edgeHitInfo, 0x3C) = bits(strikeSphereInfo->mTriangle.mNormals[3].x);
                                field<s32>(edgeHitInfo, 0x40) = bits(strikeSphereInfo->mTriangle.mNormals[3].y);
                                field<s32>(edgeHitInfo, 0x44) = bits(strikeSphereInfo->mTriangle.mNormals[3].z);
                                field<s32>(edgeHitInfo, 0x48) = bits(strikeSphereInfo->mTriangle.mVertices[0].x);
                                field<s32>(edgeHitInfo, 0x4C) = bits(strikeSphereInfo->mTriangle.mVertices[0].y);
                                field<s32>(edgeHitInfo, 0x50) = bits(strikeSphereInfo->mTriangle.mVertices[0].z);
                                s32 v39 = field<s32>(work, 0x64);
                                field<s32>(edgeHitInfo, 0x54) = field<s32>(v39, 0x38);
                                field<s32>(edgeHitInfo, 0x58) = field<s32>(v39, 0x3C);
                                s32 v40 = field<s32>(work, 0x8C);
                                field<s32>(edgeHitInfo, 0x5C) = field<s32>(v39, 0x40);
                                s32 v41 = field<s32>(work, 0x74);
                                field<s32>(v41, 0x38) = field<s32>(v40, 0x38);
                                field<s32>(v41, 0x3C) = field<s32>(v40, 0x3C);
                                field<s32>(v41, 0x40) = field<s32>(v40, 0x40);
                                hitPrismRing = (s32)data_00424B18;
                                s32 edgePrismNum = field<s32>(hitPrismRing, 0xC);
                                hitPrismCapacity = field<s32>(hitPrismRing, 0x4);
                                hitPrism = strikeSphereInfo->mTriangle.mPrism;
                                if (edgePrismNum >= hitPrismCapacity) goto L2C8;
                                field<s32>(hitPrismRing, 0xC) = edgePrismNum + 1;
                                hitPrismIndex = field<s32>(hitPrismRing, 0x8) + edgePrismNum;
                                if (hitPrismIndex < hitPrismCapacity) goto L2C6;
                            }
                            hitPrismIndex -= hitPrismCapacity;
                        L2C6:;
                            field<s32>(field<s32>(hitPrismRing, 0x0), hitPrismIndex * 4) = (s32)hitPrism;
                            goto L2C8;
                        }
                        s32 vertexOffset = i * 9;
                        f32 vertexRadius = field<f32>(work, 0x58);
                        s32 vertexHitInfo = (s32)((u8*)hitInfos + vertexOffset * 12);
                        ((sead::Vector3f*)((s32)work + 0x30))->setSub(strikeSphereInfo->mHitPosition, *(sead::Vector3f*)((s32)work + 0x110));
                        f32 moveX = moveVec.x;
                        f32 diffX = field<f32>(work, 0x30);
                        f32 moveY = moveVec.y;
                        f32 moveZ = moveVec.z;
                        f32 diffY = field<f32>(work, 0x34);
                        f32 diffZ = field<f32>(work, 0x38);
                        f32 quadA = moveX * moveX + moveY * moveY + moveZ * moveZ;
                        f32 quadB = (diffX * moveX + diffY * moveY + diffZ * moveZ) * 2.0f;
                        f32 quadC = diffX * diffX + diffY * diffY + diffZ * diffZ - vertexRadius * vertexRadius;
                        f32 discriminant = quadB * quadB - quadA * 4.0f * quadC;
                        if (!(discriminant < backRate)) {
                            f32 vertexBackRate = (quadB > backRate ? -quadB - __builtin_sqrtf(discriminant) : __builtin_sqrtf(discriminant) - quadB) * 0.5f * (backScale / quadA);
                            if (vertexBackRate < backRate) vertexBackRate = quadC / (quadA * vertexBackRate);
                            backRate = vertexBackRate;
                        }
                        i++;
                        field<f32>(vertexHitInfo, 0x0) = field<f32>(work, 0x24) - backRate;
                        copy<3>((void*)(vertexHitInfo + 4), &strikeSphereInfo->mHitPosition);
                        field<s32>(vertexHitInfo, 0x10) = (s32)strikeSphereInfo->mTriangle.mCollisionParts;
                        field<s32>(vertexHitInfo, 0x14) = (s32)strikeSphereInfo->mTriangle.mPrism;
                        field<s32>(vertexHitInfo, 0x18) = bits(strikeSphereInfo->mTriangle.mNormals[0].x);
                        field<s32>(vertexHitInfo, 0x1C) = bits(strikeSphereInfo->mTriangle.mNormals[0].y);
                        field<s32>(vertexHitInfo, 0x20) = bits(strikeSphereInfo->mTriangle.mNormals[0].z);
                        field<s32>(work, 0x34) = (s32)&strikeSphereInfo->mTriangle.mNormals[0].y;
                        field<s32>(work, 0x44) = (s32)&strikeSphereInfo->mTriangle.mNormals[1].y;
                        f32 x38 = strikeSphereInfo->mTriangle.mNormals[1].x;
                        field<s32>(work, 0x40) = vertexHitInfo + 0x28;
                        field<f32>(vertexHitInfo, 0x24) = x38;
                        field<f32>(vertexHitInfo, 0x28) = strikeSphereInfo->mTriangle.mNormals[1].y;
                        field<s32>(vertexHitInfo, 0x2C) = bits(strikeSphereInfo->mTriangle.mNormals[1].z);
                        field<s32>(vertexHitInfo, 0x30) = bits(strikeSphereInfo->mTriangle.mNormals[2].x);
                        field<s32>(vertexHitInfo, 0x34) = bits(strikeSphereInfo->mTriangle.mNormals[2].y);
                        field<s32>(vertexHitInfo, 0x38) = bits(strikeSphereInfo->mTriangle.mNormals[2].z);
                        field<s32>(vertexHitInfo, 0x3C) = bits(strikeSphereInfo->mTriangle.mNormals[3].x);
                        field<s32>(vertexHitInfo, 0x40) = bits(strikeSphereInfo->mTriangle.mNormals[3].y);
                        field<s32>(vertexHitInfo, 0x44) = bits(strikeSphereInfo->mTriangle.mNormals[3].z);
                        field<s32>(vertexHitInfo, 0x48) = bits(strikeSphereInfo->mTriangle.mVertices[0].x);
                        field<s32>(vertexHitInfo, 0x4C) = bits(strikeSphereInfo->mTriangle.mVertices[0].y);
                        field<s32>(vertexHitInfo, 0x50) = bits(strikeSphereInfo->mTriangle.mVertices[0].z);
                        s32 v10 = field<s32>(work, 0x34);
                        field<s32>(vertexHitInfo, 0x54) = field<s32>(v10, 0x38);
                        field<s32>(vertexHitInfo, 0x58) = field<s32>(v10, 0x3C);
                        s32 v11 = field<s32>(work, 0x44);
                        field<s32>(vertexHitInfo, 0x5C) = field<s32>(v10, 0x40);
                        s32 v12 = field<s32>(work, 0x40);
                        field<s32>(v12, 0x38) = field<s32>(v11, 0x38);
                        field<s32>(v12, 0x3C) = field<s32>(v11, 0x3C);
                        field<s32>(v12, 0x40) = field<s32>(v11, 0x40);
                        otherPrismRing = (s32)data_00424B18;
                        otherPrism = strikeSphereInfo->mTriangle.mPrism;
                        s32 vertexPrismNum = field<s32>(otherPrismRing, 0xC);
                        s32 vertexPrismCapacity = field<s32>(otherPrismRing, 0x4);
                        if (vertexPrismNum >= vertexPrismCapacity) goto L2C8;
                        field<s32>(otherPrismRing, 0xC) = vertexPrismNum + 1;
                        otherPrismIndex = field<s32>(otherPrismRing, 0x8) + vertexPrismNum;
                        if (otherPrismIndex >= vertexPrismCapacity) otherPrismIndex -= vertexPrismCapacity;
                    } else {
                        otherPrismRing = (s32)data_00424B18;
                        otherPrism = strikeSphereInfo->mTriangle.mPrism;
                        s32 missPrismCapacity = field<s32>(otherPrismRing, 0x4);
                        s32 missPrismNum = field<s32>(otherPrismRing, 0xC);
                        if (missPrismNum >= missPrismCapacity) goto L2C8;
                        field<s32>(otherPrismRing, 0xC) = missPrismNum + 1;
                        otherPrismIndex = field<s32>(otherPrismRing, 0x8) + missPrismNum;
                        if (otherPrismIndex >= missPrismCapacity) otherPrismIndex -= missPrismCapacity;
                    }
                    field<s32>(field<s32>(otherPrismRing, 0x0), otherPrismIndex * 4) = (s32)otherPrism;
                L2C8:;
                    j++;
                    if ((u32)j >= (u32)strikeNum) break;
                }
            }
        L2CB:;
            if (maxHitInfoNum <= i) break;
            ((al::SphereInterpolator*)work)->nextStep();
        } while (field<s32>(work, 0x28) != 0x3F800000 || field<s32>(work, 0x24) != 0x3F800000);
    }
    s32 hitInfosEndOffset = i * 9;
    al::SphereMoveHitInfo* hitInfosEnd = (al::SphereMoveHitInfo*)((u8*)hitInfos + hitInfosEndOffset * 12);
    if (hitInfos != hitInfosEnd) {
        s32 scaledSize = (s32)(((s64)0x4BDA12F7 * (s32)((u8*)hitInfosEnd + -(s32)hitInfos)) >> 32);
        al::sortSphereMoveHitInfo(hitInfos, hitInfosEnd, (scaledSize >> 5) - (scaledSize >> 0x1F), (void*)&al::isLessMoveRate);
        if ((s32)((u8*)hitInfosEnd + -(s32)hitInfos) <= 0x72B) {
            al::insertionSortSphereMoveHitInfo(hitInfos, hitInfosEnd, (void*)&al::isLessMoveRate);
        } else {
            al::insertionSortSphereMoveHitInfo(hitInfos, (al::SphereMoveHitInfo*)((u8*)hitInfos + 0x6C0), (void*)&al::isLessMoveRate);
            void* insertPtr = (u8*)hitInfos + 0x6C0;
            field<s32>(work, 0xCC) = (s32)insertPtr;
            field<s32>(work, 0x98) = (s32)hitInfosEnd;
            if ((s32)insertPtr != (s32)hitInfosEnd) {
                do {
                    al::SphereMoveHitInfo* insertPos = (al::SphereMoveHitInfo*)insertPtr;
                    memcpy((void*)((s32)work + 0x2C), insertPtr, 0x6C);
                    al::SphereMoveHitInfo* prevHitInfo = (al::SphereMoveHitInfo*)((u8*)insertPos + -0x6C);
                    bool isLess = al::isLessMoveRate(*(al::SphereMoveHitInfo*)((s32)work + 0x2C), *prevHitInfo);
                    if (isLess) {
                        do {
                            insertPos->mMoveRate = prevHitInfo->mMoveRate;
                            insertPos->mHitPosition.x = prevHitInfo->mHitPosition.x;
                            insertPos->mHitPosition.y = prevHitInfo->mHitPosition.y;
                            f32* p3 = &prevHitInfo->mTriangle.mNormals[1].y;
                            insertPos->mHitPosition.z = prevHitInfo->mHitPosition.z;
                            f32* p4 = &prevHitInfo->mTriangle.mNormals[0].y;
                            f32* p5 = &insertPos->mTriangle.mNormals[1].y;
                            insertPos->mTriangle.mCollisionParts = prevHitInfo->mTriangle.mCollisionParts;
                            insertPos->mTriangle.mPrism = prevHitInfo->mTriangle.mPrism;
                            insertPos->mTriangle.mNormals[0] = prevHitInfo->mTriangle.mNormals[0];
                            f32* p6 = &insertPos->mTriangle.mNormals[0].y;
                            insertPos->mTriangle.mNormals[1] = prevHitInfo->mTriangle.mNormals[1];
                            insertPos->mTriangle.mNormals[2] = prevHitInfo->mTriangle.mNormals[2];
                            insertPos->mTriangle.mNormals[3] = prevHitInfo->mTriangle.mNormals[3];
                            insertPos->mTriangle.mVertices[0] = prevHitInfo->mTriangle.mVertices[0];
                            insertPos = prevHitInfo;
                            prevHitInfo = (al::SphereMoveHitInfo*)((u8*)prevHitInfo + -0x6C);
                            p6[14] = p4[14];
                            p6[15] = p4[15];
                            p6[16] = p4[16];
                            p5[14] = p3[14];
                            p5[15] = p3[15];
                            p5[16] = p3[16];
                            isLessNext = al::isLessMoveRate(*(al::SphereMoveHitInfo*)((s32)work + 0x2C), *prevHitInfo);
                        } while (isLessNext);
                    }
                    insertPos->mMoveRate = field<f32>(work, 0x2C);
                    insertPos->mHitPosition.x = field<f32>(work, 0x30);
                    insertPos->mHitPosition.y = field<f32>(work, 0x34);
                    insertPos->mHitPosition.z = field<f32>(work, 0x38);
                    insertPos->mTriangle.copy(*(al::Triangle*)((s32)work + 0x3C));
                    insertPtr = (void*)(field<s32>(work, 0xCC) + 0x6C);
                    insertEnd = field<s32>(work, 0x98);
                    field<s32>(work, 0xCC) = (s32)insertPtr;
                } while ((u32)(s32)insertPtr != (u32)insertEnd);
            }
        }
    }
    return i;
}

void al::turnQuatUpToDir(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 rate)
{
    sead::Vector3f up;
    f32 angle;
    sead::Quatf rotation;
    sead::Vector3f targetUp;
    sead::Vector3f axis;
    al::rotateVecByQuat(&up, quat, sead::Vector3f::ey);
    if (!(up.x * dir.x + up.y * dir.y + up.z * dir.z >= 0.0f) && al::isParallelDirection(up, dir, 0.01f)) al::turnRandomVector(&up, up, 0.001f);
    al::normalizeOrZero(&up);
    targetUp.x = dir.x;
    targetUp.y = dir.y;
    targetUp.z = dir.z;
    al::normalizeOrZero(&targetUp);
    angle = 0.0f;
    if (!al::calcRotationAxisAngle(&axis, &angle, up, targetUp)) {
        rotation = *&sead::Quatf::unit;
    } else {
        makeQuat(&rotation, &axis, angle * rate);
    }
    multiplyQuat(outQuat, &rotation, (sead::Quatf*)&quat);
    sead::normalizeQuat(outQuat);
}
