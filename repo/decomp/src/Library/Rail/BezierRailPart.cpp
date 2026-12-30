#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::BezierRailPart::set(const sead::Vector3f& start, const sead::Vector3f& startHandle, const sead::Vector3f& endHandle, const sead::Vector3f& end)
{
    sead::Vector3f startToHandle;
    sead::Vector3f handleToHandle;
    sead::Vector3f startBend;
    sead::Vector3f bendDiff;
    sead::Vector3f handleToEnd;
    sead::Vector3f endBend;
    startToHandle.setSub(startHandle, start);
    handleToHandle.setSub(endHandle, startHandle);
    handleToEnd.setSub(end, endHandle);
    startBend.setSub(handleToHandle, startToHandle);
    endBend.setSub(handleToEnd, handleToHandle);
    bendDiff.setSub(endBend, startBend);
    mStart.x = start.x;
    mStart.y = start.y;
    mStart.z = start.z;
    mCoefficient1.setMul(startToHandle, 3.0f);
    mCoefficient2.setMul(startBend, 3.0f);
    mCoefficient3 = bendDiff;
    mLength = calcLength(0xA, 0.0f, 1.0f);
}

al::BezierRailPart::BezierRailPart()
{
    mStart = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mCoefficient1.z = sead::Vector3f::zero.z;
    mCoefficient1.x = x;
    mCoefficient1.y = y;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mCoefficient2.z = sead::Vector3f::zero.z;
    mCoefficient2.x = x2;
    mCoefficient2.y = y2;
    f32 x3 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    mCoefficient3.z = sead::Vector3f::zero.z;
    mCoefficient3.x = x3;
    mCoefficient3.y = y3;
    mLength = 0.0f;
}
