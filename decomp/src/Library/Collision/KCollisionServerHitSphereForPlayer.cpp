#include "Library/Collision/KCollisionServerHitSphereForPlayer.hpp"

#include "Library/Collision/CollisionLocation.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::KCollisionServer::hitSphereForPlayer(al::KCPrismData* prism, const sead::Vector3f& position, f32* depth, f32 radius, CollisionLocation* location)
{
    f32 cosEdge31;
    f32 cosEdge23;
    f32 cosEdge12;
    f32 pushDepth;
    f32 cornerX;
    f32 cornerY;
    f32 cornerZ;
    f32 x22;
    f32 y5;
    f32 z5;
    f32 x23;
    f32 y6;
    f32 z6;
    f32 x24;
    f32 x25;
    f32 x10;
    f32 y;
    f32 z;
    f32 x11;
    f32 y2;
    f32 z2;
    f32 x12;
    f32 x13;
    f32 x18;
    f32 y3;
    f32 z3;
    f32 x19;
    f32 y4;
    f32 z4;
    f32 x20;
    f32 x21;
    f32 cornerDistSq;
    *location = cCollisionLocation_None;
    al::KCPrismHeader* header = mHeader;
    u16 positionIndex = prism->mPositionIndex;
    u16 edgeNormal1Index = prism->mEdgeNormal1Index;
    sead::Vector3f* normals = header->mNormals;
    sead::Vector3f* origin = &header->mPositions[positionIndex];
    sead::Vector3f* edgeNormal1 = &normals[edgeNormal1Index];
    f32 relX = position.x - origin->x;
    f32 x2 = position.y - origin->y;
    f32 relZ = position.z - origin->z;
    f32 edgeDist1 = relX * edgeNormal1->x + x2 * edgeNormal1->y + relZ * edgeNormal1->z;
    if (!(edgeDist1 >= radius)) {
        u16 edgeNormal2Index = prism->mEdgeNormal2Index;
        sead::Vector3f* edgeNormal2 = &normals[edgeNormal2Index];
        f32 edgeDist2 = relX * edgeNormal2->x + x2 * edgeNormal2->y + relZ * edgeNormal2->z;
        if (!(edgeDist2 >= radius)) {
            u16 edgeNormal3Index = prism->mEdgeNormal3Index;
            sead::Vector3f* edgeNormal3 = &normals[edgeNormal3Index];
            f32 edgeDist3 = relX * edgeNormal3->x + x2 * edgeNormal3->y + relZ * edgeNormal3->z - prism->mHeight;
            if (!(edgeDist3 >= radius)) {
                u16 faceNormalIndex = prism->mFaceNormalIndex;
                sead::Vector3f* faceNormal = &normals[faceNormalIndex];
                f32 faceDist = relX * faceNormal->x + x2 * faceNormal->y + relZ * faceNormal->z;
                *depth = radius - faceDist;
                if (!(radius - faceDist < 0.0f)) {
                    if (!(edgeDist1 > edgeDist2)) {
                        if (edgeDist2 > edgeDist3) {
                            if (edgeDist2 <= 0.0f) {
                                if (mHeader->mThickness < radius - faceDist) return false;
                                goto LB4;
                            }
                            if (!(edgeDist3 > edgeDist1)) {
                                cosEdge12 = edgeNormal2->x * edgeNormal1->x + edgeNormal2->y * edgeNormal1->y + edgeNormal2->z * edgeNormal1->z;
                                if (!(edgeDist2 * cosEdge12 > edgeDist1)) goto LE9;
                            } else {
                                cosEdge23 = edgeNormal2->x * edgeNormal3->x + edgeNormal2->y * edgeNormal3->y + edgeNormal2->z * edgeNormal3->z;
                                if (!(edgeDist2 * cosEdge23 > edgeDist3)) goto LFC;
                            }
                            if (edgeDist2 > faceDist) return false;
                            *depth = radius * radius - edgeDist2 * edgeDist2;
                            *location = cCollisionLocation_Edge2;
                            goto LDE;
                        }
                    } else if (edgeDist1 > edgeDist3) {
                        if (edgeDist1 <= 0.0f) {
                            if (mHeader->mThickness < radius - faceDist) return false;
                            goto LB4;
                        }
                        if (!(edgeDist2 > edgeDist3)) {
                            cosEdge31 = edgeNormal1->x * edgeNormal3->x + edgeNormal1->y * edgeNormal3->y + edgeNormal1->z * edgeNormal3->z;
                            if (!(edgeDist1 * cosEdge31 > edgeDist3)) goto L10D;
                        } else {
                            cosEdge12 = edgeNormal1->x * edgeNormal2->x + edgeNormal1->y * edgeNormal2->y + edgeNormal1->z * edgeNormal2->z;
                            if (!(edgeDist1 * cosEdge12 > edgeDist2)) goto LE9;
                        }
                        if (edgeDist1 > faceDist) return false;
                        *depth = radius * radius - edgeDist1 * edgeDist1;
                        *location = cCollisionLocation_Edge1;
                        goto LDE;
                    }
                    if (edgeDist3 <= 0.0f) {
                        if (mHeader->mThickness < radius - faceDist) return false;
                        goto LB4;
                    }
                    if (!(edgeDist1 > edgeDist2)) {
                        cosEdge23 = edgeNormal3->x * edgeNormal2->x + edgeNormal3->y * edgeNormal2->y + edgeNormal3->z * edgeNormal2->z;
                        if (!(edgeDist3 * cosEdge23 > edgeDist2)) goto LFC;
                    } else {
                        cosEdge31 = edgeNormal3->x * edgeNormal1->x + edgeNormal3->y * edgeNormal1->y + edgeNormal3->z * edgeNormal1->z;
                        if (!(edgeDist3 * cosEdge31 > edgeDist1)) goto L10D;
                    }
                    if (edgeDist3 > faceDist) return false;
                    *depth = radius * radius - edgeDist3 * edgeDist3;
                    *location = cCollisionLocation_Edge3;
                    goto LDE;
                LFC:;
                    x10 = edgeNormal2->x;
                    y = edgeNormal2->y;
                    z = edgeNormal2->z;
                    x11 = edgeNormal3->x;
                    y2 = edgeNormal3->y;
                    z2 = edgeNormal3->z;
                    *location = cCollisionLocation_Corner2;
                    x12 = (cosEdge23 * edgeDist3 - edgeDist2) / (cosEdge23 * cosEdge23 - 1.0f);
                    x13 = edgeDist3 - x12 * cosEdge23;
                    cornerX = x10 * x12 + x13 * x11;
                    cornerY = y * x12 + x13 * y2;
                    cornerZ = z * x12 + x13 * z2;
                    goto L11D;
                L10D:;
                    x18 = edgeNormal3->x;
                    y3 = edgeNormal3->y;
                    z3 = edgeNormal3->z;
                    x19 = edgeNormal1->x;
                    y4 = edgeNormal1->y;
                    z4 = edgeNormal1->z;
                    *location = cCollisionLocation_Corner3;
                    x20 = (cosEdge31 * edgeDist1 - edgeDist3) / (cosEdge31 * cosEdge31 - 1.0f);
                    x21 = edgeDist1 - x20 * cosEdge31;
                    cornerX = x18 * x20 + x21 * x19;
                    cornerY = y3 * x20 + x21 * y4;
                    cornerZ = z3 * x20 + x21 * z4;
                    goto L11D;
                LE9:;
                    x22 = edgeNormal1->x;
                    y5 = edgeNormal1->y;
                    z5 = edgeNormal1->z;
                    x23 = edgeNormal2->x;
                    y6 = edgeNormal2->y;
                    z6 = edgeNormal2->z;
                    *location = cCollisionLocation_Corner1;
                    x24 = (cosEdge12 * edgeDist2 - edgeDist1) / (cosEdge12 * cosEdge12 - 1.0f);
                    x25 = edgeDist2 - x24 * cosEdge12;
                    cornerX = x22 * x24 + x25 * x23;
                    cornerY = y5 * x24 + x25 * y6;
                    cornerZ = z5 * x24 + x25 * z6;
                L11D:;
                    cornerDistSq = cornerX * cornerX + cornerY * cornerY + cornerZ * cornerZ;
                    if (__builtin_sqrtf(cornerDistSq) >= radius || faceDist < __builtin_sqrtf(cornerDistSq) * 0.707106f) goto LE5;
                    *depth = radius * radius - cornerDistSq;
                LDE:;
                    pushDepth = __builtin_sqrtf(*depth) - faceDist;
                    *depth = pushDepth;
                    if (!(pushDepth < 0.0f)) return true;
                LE5:;
                    *location = cCollisionLocation_None;
                    return false;
                LB4:;
                    *location = cCollisionLocation_Face;
                    return true;
                }
            }
        }
    }
    return false;
}
