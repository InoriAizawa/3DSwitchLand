#include "Library/Area/AreaShapeCubeTypes.hpp"
#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

al::AreaShapeCube::AreaShapeCube(bool isBottomBase)
{
    mIsBottomBase = isBottomBase;
}

bool al::AreaShapeCube::isInVolume(const sead::Vector3f& position)
{
    sead::Vector3f localPos;
    f32 bottom;
    f32 top;
    s32 isInside;
    localPos = *&sead::Vector3f::zero;
    calcLocalPos(&localPos, position);
    f32 y = localPos.y;
    if (mIsBottomBase == 1) {
        bottom = 0.0f;
        top = 1000.0f;
    } else {
        bottom = -500.0f;
        top = 500.0f;
    }
    if (!(y < bottom) && !(y > top)) {
        f32 x7 = localPos.x;
        if (x7 >= -500.0f && x7 <= 500.0f) {
            f32 z = localPos.z;
            if (z >= -500.0f && z <= 500.0f) {
                isInside = 1;
                return isInside;
            }
        }
    }
    isInside = 0;
    return isInside;
}

bool al::AreaShapeCube::checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end)
{
    sead::Vector3f vector31;
    sead::Vector3f vector30;
    sead::Vector3f vector29;
    sead::Vector3f vector28;
    sead::Vector3f vector27;
    sead::Vector3f vector26;
    sead::Vector3f vector25;
    sead::Vector3f vector24;
    sead::Vector3f vector23;
    sead::Vector3f vector22;
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f localHitPos8;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f localHitPos7;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f localHitPos6;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f localHitPos5;
    sead::Vector3f vector6;
    sead::Vector3f localHitPos2;
    sead::Vector3f localHitPos4;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f localHitPos3;
    sead::Vector3f vector3;
    sead::Vector3f localDir;
    sead::Vector3f localStart;
    sead::Vector3f vector2;
    sead::Vector3f localHitPos;
    sead::Vector3f localEnd;
    sead::Vector3f vector;
    f32 bottom;
    f32 top;
    f32 x37;
    f32 x17;
    f32 x56;
    f32 x = 1000.0f;
    bool v = mIsBottomBase;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    if (v != 1) bottom = -500.0f;
    if (v == 1) {
        top = x;
        bottom = 0.0f;
    } else {
        top = 500.0f;
    }
    localStart.x = x2;
    localStart.y = y;
    localStart.z = z;
    calcLocalPos(&localStart, start);
    localEnd = *&sead::Vector3f::zero;
    calcLocalPos(&localEnd, end);
    vector2.setSub(localEnd, localStart);
    f32 z2 = vector2.z;
    f32 y2 = vector2.y;
    localDir.x = vector2.x;
    localDir.y = y2;
    localDir.z = z2;
    f32 y3 = localStart.y;
    if (mIsBottomBase == 1) {
        x17 = 0.0f;
    } else {
        x17 = -500.0f;
        x = 500.0f;
    }
    if (!(y3 < x17) && !(y3 > x)) {
        f32 x18 = localStart.x;
        if (x18 >= -500.0f && x18 <= 500.0f) {
            f32 z3 = localStart.z;
            if (z3 >= -500.0f && z3 <= 500.0f) {
                if (!(y2 > 0.0f)) {
                    if (y2 < 0.0f) {
                        f32 exitRateBottom = (bottom - y3) / (localEnd.y - y3);
                        if (exitRateBottom >= 0.0f && exitRateBottom <= 1.0f) {
                            vector20.setMul(localDir, exitRateBottom);
                            localHitPos6 = vector20;
                            vector21.setAdd(localHitPos6, localStart);
                            f32 z12 = vector21.z;
                            f32 x83 = vector21.x;
                            f32 y10 = vector21.y;
                            localHitPos2.z = z12;
                            localHitPos2.x = x83;
                            localHitPos2.y = y10;
                            if (x83 >= -500.0f && x83 <= 500.0f && z12 >= -500.0f && z12 <= 500.0f) goto L1CD;
                        }
                    }
                } else {
                    f32 exitRateTop = (top - y3) / (localEnd.y - y3);
                    if (0.0f <= exitRateTop && exitRateTop <= 1.0f) {
                        vector22.setMul(localDir, exitRateTop);
                        localHitPos7 = vector22;
                        vector23.setAdd(localHitPos7, localStart);
                        f32 z13 = vector23.z;
                        f32 x92 = vector23.x;
                        f32 y11 = vector23.y;
                        localHitPos2.z = z13;
                        localHitPos2.x = x92;
                        localHitPos2.y = y11;
                        if (x92 >= -500.0f && x92 <= 500.0f && z13 >= -500.0f && z13 <= 500.0f) goto L1CD;
                    }
                }
                f32 x93 = localDir.z;
                if (!(x93 > 0.0f)) {
                    if (x93 < 0.0f) {
                        f32 z14 = localStart.z;
                        f32 exitRateBack = (-500.0f - z14) / (localEnd.z - z14);
                        if (exitRateBack >= 0.0f && exitRateBack <= 1.0f) {
                            vector24.setMul(localDir, exitRateBack);
                            localHitPos8 = vector24;
                            vector25.setAdd(localHitPos8, localStart);
                            f32 x102 = vector25.x;
                            f32 z15 = vector25.z;
                            f32 y12 = vector25.y;
                            localHitPos2.x = x102;
                            localHitPos2.y = y12;
                            localHitPos2.z = z15;
                            if (x102 >= -500.0f && x102 <= 500.0f && bottom <= y12 && top >= y12) goto L1CD;
                        }
                    }
                } else {
                    f32 z16 = localStart.z;
                    f32 exitRateFront = (500.0f - z16) / (localEnd.z - z16);
                    if (0.0f <= exitRateFront && exitRateFront <= 1.0f) {
                        vector26.setMul(localDir, exitRateFront);
                        vector11 = vector26;
                        vector27.setAdd(vector11, localStart);
                        f32 x111 = vector27.x;
                        f32 z17 = vector27.z;
                        f32 y13 = vector27.y;
                        localHitPos.x = x111;
                        localHitPos.y = y13;
                        localHitPos.z = z17;
                        if (x111 >= -500.0f && x111 <= 500.0f && bottom <= y13 && y13 <= top) goto L1FD;
                    }
                }
                f32 x112 = localDir.x;
                if (x112 > 0.0f) {
                    f32 x122 = localStart.x;
                    f32 exitRateRight = (500.0f - x122) / (localEnd.x - x122);
                    if (!(0.0f <= exitRateRight) || exitRateRight > 1.0f) return false;
                    vector30.setMul(localDir, exitRateRight);
                    vector15 = vector30;
                    vector31.setAdd(vector15, localStart);
                    f32 z19 = vector31.z;
                    f32 y15 = vector31.y;
                    localHitPos.x = vector31.x;
                    localHitPos.y = y15;
                    localHitPos.z = z19;
                    if (z19 < -500.0f || z19 > 500.0f || !(bottom <= y15) || !(y15 <= top)) return false;
                    goto L1FD;
                }
                if (!(x112 < 0.0f)) return false;
                f32 x113 = localStart.x;
                f32 exitRateLeft = (-500.0f - x113) / (localEnd.x - x113);
                if (!(exitRateLeft >= 0.0f) || exitRateLeft > 1.0f) return false;
                vector28.setMul(localDir, exitRateLeft);
                vector13 = vector28;
                vector29.setAdd(vector13, localStart);
                f32 z18 = vector29.z;
                f32 y14 = vector29.y;
                localHitPos.x = vector29.x;
                localHitPos.y = y14;
                localHitPos.z = z18;
                if (z18 < -500.0f || z18 > 500.0f || !(bottom <= y14) || !(y14 <= top)) return false;
                goto L1FD;
            }
        }
    }
    if (!(y2 > 0.0f)) {
        if (y2 < 0.0f) {
            f32 enterRateTop = (top - y3) / (localEnd.y - y3);
            if (enterRateTop >= 0.0f && enterRateTop <= 1.0f) {
                vector.setMul(localDir, enterRateTop);
                vector4 = vector;
                vector3.setAdd(vector4, localStart);
                f32 z4 = vector3.z;
                f32 x27 = vector3.x;
                f32 y4 = vector3.y;
                localHitPos.z = z4;
                localHitPos.x = x27;
                localHitPos.y = y4;
                if (x27 >= -500.0f && x27 <= 500.0f && z4 >= -500.0f && z4 <= 500.0f) goto L1FD;
            }
        }
    } else {
        f32 enterRateBottom = (bottom - y3) / (localEnd.y - y3);
        if (0.0f <= enterRateBottom && enterRateBottom <= 1.0f) {
            vector5.setMul(localDir, enterRateBottom);
            localHitPos3 = vector5;
            vector6.setAdd(localHitPos3, localStart);
            f32 z5 = vector6.z;
            f32 x36 = vector6.x;
            f32 y5 = vector6.y;
            localHitPos2.z = z5;
            localHitPos2.x = x36;
            localHitPos2.y = y5;
            if (x36 >= -500.0f && x36 <= 500.0f && z5 >= -500.0f && z5 <= 500.0f) goto L1CD;
        }
    }
    x37 = localDir.z;
    if (!(x37 > 0.0f)) {
        if (x37 < 0.0f) {
            f32 z6 = localStart.z;
            f32 enterRateFront = (500.0f - z6) / (localEnd.z - z6);
            if (enterRateFront >= 0.0f && enterRateFront <= 1.0f) {
                vector8.setMul(localDir, enterRateFront);
                localHitPos4 = vector8;
                vector10.setAdd(localHitPos4, localStart);
                f32 x46 = vector10.x;
                f32 z7 = vector10.z;
                f32 y6 = vector10.y;
                localHitPos2.x = x46;
                localHitPos2.y = y6;
                localHitPos2.z = z7;
                if (x46 >= -500.0f && x46 <= 500.0f && bottom <= y6 && top >= y6) goto L1CD;
            }
        }
    } else {
        f32 z8 = localStart.z;
        f32 enterRateBack = (-500.0f - z8) / (localEnd.z - z8);
        if (0.0f <= enterRateBack && enterRateBack <= 1.0f) {
            vector12.setMul(localDir, enterRateBack);
            localHitPos5 = vector12;
            vector14.setAdd(localHitPos5, localStart);
            f32 x55 = vector14.x;
            f32 z9 = vector14.z;
            f32 y7 = vector14.y;
            localHitPos2.x = x55;
            localHitPos2.y = y7;
            localHitPos2.z = z9;
            if (x55 >= -500.0f && x55 <= 500.0f && bottom <= y7 && y7 <= top) goto L1CD;
        }
    }
    x56 = localDir.x;
    if (!(x56 > 0.0f)) {
        if (x56 < 0.0f) {
            f32 x57 = localStart.x;
            f32 enterRateRight = (500.0f - x57) / (localEnd.x - x57);
            if (enterRateRight >= 0.0f && enterRateRight <= 1.0f) {
                vector16.setMul(localDir, enterRateRight);
                vector7 = vector16;
                vector17.setAdd(vector7, localStart);
                f32 z10 = vector17.z;
                f32 y8 = vector17.y;
                localHitPos.x = vector17.x;
                localHitPos.y = y8;
                localHitPos.z = z10;
                if (z10 >= -500.0f && z10 <= 500.0f && bottom <= y8 && y8 <= top) goto L1FD;
            }
        }
    } else {
        f32 x66 = localStart.x;
        f32 enterRateLeft = (-500.0f - x66) / (localEnd.x - x66);
        if (0.0f <= enterRateLeft && enterRateLeft <= 1.0f) {
            vector18.setMul(localDir, enterRateLeft);
            vector9 = vector18;
            vector19.setAdd(vector9, localStart);
            f32 z11 = vector19.z;
            f32 y9 = vector19.y;
            localHitPos.x = vector19.x;
            localHitPos.y = y9;
            localHitPos.z = z11;
            if (z11 >= -500.0f && z11 <= 500.0f && bottom <= y9 && y9 <= top) goto L1FD;
        }
    }
    return false;
L1FD:;
    calcWorldPos(hitPos, localHitPos);
    return true;
L1CD:;
    calcWorldPos(hitPos, localHitPos2);
    return true;
}

bool al::AreaShape::calcWorldPos(sead::Vector3f* outPos, const sead::Vector3f& localPos)
{
    if (al::isNearZero(mScale.x, 0.001f) || al::isNearZero(mScale.y, 0.001f) || al::isNearZero(mScale.z, 0.001f)) return false;
    multiplyComponents(outPos, (sead::Vector3f*)&localPos, &mScale);
    sead::Matrix34f* baseMtx = mBaseMtx;
    if (baseMtx) transformVector(outPos, baseMtx, outPos);
    return true;
}
