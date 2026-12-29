#include "Library/Math/RumbleCalculatorCosMultLinearParts.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Math/RumbleCalculatorCosMultLinear.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::RumbleCalculatorCosMultLinear::calcValues(sead::Vector3f* out, const sead::Vector3f& angles)
{
    f32 cosX = cosF(angles.x);
    f32 cosY = cosF(angles.y);
    f32 cosZ = cosF(angles.z);
    out->x = cosX;
    out->y = cosY;
    out->z = cosZ;
}

al::RumbleCalculatorCosMultLinear::RumbleCalculatorCosMultLinear(u32 maxStep, f32 cycleNum, f32 axisPhase, f32 strength)
{
    mStep = maxStep;
    mMaxStep = maxStep;
    mRumble.x = 0.0f;
    mRumble.y = 0.0f;
    mRumble.z = 0.0f;
    mCycleNum = cycleNum;
    mAxisPhase = axisPhase;
    mStrength = strength;
}
