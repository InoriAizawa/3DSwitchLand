#include "Library/Math/ParabolicPath.hpp"

#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::ParabolicPath::initFromUpVector(const sead::Vector3f& start, const sead::Vector3f& end, const sead::Vector3f& up, f32 height)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f startToEnd;
    sead::Vector3f verticalVec;
    sead::Vector3f vector;
    mUpDir = up;
    vector.setSub(end, start);
    f32 endHeight = mUpDir.x * vector.x + mUpDir.y * vector.y + mUpDir.z * vector.z;
    vector2.setSub(end, start);
    startToEnd = vector2;
    vector3.setMul(mUpDir, endHeight);
    verticalVec = vector3;
    vector4.setSub(startToEnd, verticalVec);
    mHorizontalDir = vector4;
    al::separateScalarAndDirection(&mHorizontalDistance, &mHorizontalDir, mHorizontalDir);
    al::calcJumpArcCoef(&mCoefA, &mCoefB, height, endHeight);
    mStart = start;
}

al::ParabolicPath::ParabolicPath()
{
    mStart.x = 0.0f;
    mStart.y = 0.0f;
    mStart.z = 0.0f;
    mUpDir.x = 0.0f;
    mUpDir.y = 1.0f;
    mUpDir.z = 0.0f;
    mHorizontalDir.x = 0.0f;
    mHorizontalDir.y = 0.0f;
    mHorizontalDir.z = 1.0f;
    mCoefA = 0.0f;
    mCoefB = 0.0f;
    mHorizontalDistance = 0.0f;
}
