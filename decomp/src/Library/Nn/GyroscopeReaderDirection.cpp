#include "Library/Nn/GyroscopeReaderDirection.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Direction.hpp"
#include "Library/Nn/GyroscopeLowCalibrateParam.hpp"
#include "Library/Nn/NormalizeDirection.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_00430C80[];

void nn::hid::GyroscopeReader::SetDirection(const nn::hid::Direction& direction)
{
    copy<4>(&mStatus.direction, &direction);
    copy<5>(&mStatus.direction.y.y, &direction.y.y);
}

void nn::hid::GyroscopeReader::EnableZeroPlay()
{
    mIsEnableZeroPlay = true;
}

void nn::hid::GyroscopeReader::DisableAccRevise()
{
    mIsEnableAccRevise = false;
}

void nn::hid::GyroscopeReader::SetZeroPlayParam(f32 radius)
{
    mZeroPlayRadius = radius;
}

f32 nn::hid::GyroscopeReader::UpdateDirection()
{
    s32 old[9];
    copy<5>(old, &mStatus.direction);
    copy<4>((void*)((s32)old + 0x14), &mStatus.direction.y.z);
    f32 x = mMagnification * mStatus.speed.x;
    f32 x2 = mDegreePerStep * x;
    f32 angleX = mRadianPerStep * ((1.0f + x2 * x2 * 0.0001f) * x);
    mStatus.direction.y.x = mStatus.direction.y.x + angleX * field<f32>(old, 0x18);
    mStatus.direction.y.y = mStatus.direction.y.y + angleX * field<f32>(old, 0x1C);
    mStatus.direction.y.z = mStatus.direction.y.z + angleX * field<f32>(old, 0x20);
    mStatus.direction.z.x = mStatus.direction.z.x - angleX * field<f32>(old, 0xC);
    mStatus.direction.z.y = mStatus.direction.z.y - angleX * field<f32>(old, 0x10);
    mStatus.direction.z.z = mStatus.direction.z.z - angleX * field<f32>(old, 0x14);
    f32 x4 = mMagnification * mStatus.speed.y;
    f32 x5 = mDegreePerStep * x4;
    f32 angleY = mRadianPerStep * ((1.0f + x5 * x5 * 0.0001f) * x4);
    mStatus.direction.z.x = mStatus.direction.z.x + angleY * field<f32>(old, 0x0);
    mStatus.direction.z.y = mStatus.direction.z.y + angleY * field<f32>(old, 0x4);
    mStatus.direction.z.z = mStatus.direction.z.z + angleY * field<f32>(old, 0x8);
    mStatus.direction.x.x = mStatus.direction.x.x - angleY * field<f32>(old, 0x18);
    mStatus.direction.x.y = mStatus.direction.x.y - angleY * field<f32>(old, 0x1C);
    mStatus.direction.x.z = mStatus.direction.x.z - angleY * field<f32>(old, 0x20);
    f32 x7 = mMagnification * mStatus.speed.z;
    f32 x8 = mDegreePerStep * x7;
    f32 angleZ = mRadianPerStep * ((1.0f + x8 * x8 * 0.0001f) * x7);
    mStatus.direction.x.x = mStatus.direction.x.x + angleZ * field<f32>(old, 0xC);
    mStatus.direction.x.y = mStatus.direction.x.y + angleZ * field<f32>(old, 0x10);
    mStatus.direction.x.z = mStatus.direction.x.z + angleZ * field<f32>(old, 0x14);
    mStatus.direction.y.x = mStatus.direction.y.x - angleZ * field<f32>(old, 0x0);
    mStatus.direction.y.y = mStatus.direction.y.y - angleZ * field<f32>(old, 0x4);
    mStatus.direction.y.z = mStatus.direction.y.z - angleZ * field<f32>(old, 0x8);
    nn::hid::normalizeDirection(&mStatus.direction, 2.999f);
    return 2.999f;
}

void nn::hid::GyroscopeReader::ResetAxisRotationMatrix()
{
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    copy<6>(&mAxisRotationMtx, (void*)&sIdentityMtx34);
    copy<6>(&mAxisRotationMtx.m[1][2], (void*)data_00430C80);
    mAccelerometerReader.SetAxisRotationMatrix(sIdentityMtx34);
    mAccelerometerReader.ResetAxisRotationMatrix();
}

static void checkResult(s32 result)
{
    if (result < 0) {
        nn::dbg::callResultPanicHandler(result, "", 0, "");
        nn::dbg::Break(0);
    }
}

// What the console measured at the factory: the raw speed of each axis when it stands still, and when it turns to both sides.
void nn::hid::GyroscopeReader::ReadCalibration()
{
    const f64 cCalibratedDegrees = 936.0;                                   // from one side to the other, in a second

    nn::hid::GyroscopeLowCalibrateParam param;
    checkResult(nn::hid::Ipc::GetGyroscopeLowCalibrateParam(&param));
    const f64 rawPerDegreeX = (param.mPlusX - param.mMinusX) * (1.0 / cCalibratedDegrees);
    const f64 rawPerDegreeY = (param.mPlusY - param.mMinusY) * (1.0 / cCalibratedDegrees);
    const f64 rawPerDegreeZ = (param.mPlusZ - param.mMinusZ) * (1.0 / cCalibratedDegrees);

    f32 rawToDegrees;
    checkResult(nn::hid::Ipc::GetGyroscopeLowRawToDpsCoefficient(&rawToDegrees));
    const f64 coefficient = rawToDegrees;
    mSpeedScale.x = mSpeedScale.y = mSpeedScale.z = 1.0f / ((f32)coefficient * 360.0f);
    mRawScale[0] = coefficient / rawPerDegreeX;
    mRawScale[1] = coefficient / rawPerDegreeY;
    mRawScale[2] = coefficient / rawPerDegreeZ;
    mZeroOffset.x = param.mZeroX;
    mZeroOffset.y = param.mZeroY;
    mZeroOffset.z = param.mZeroZ;
}

// Pulls the direction slowly to where the accelerometer says down is, if it measures about one g. Gives how far it still is from there.
f32 nn::hid::GyroscopeReader::ReviseDirectionByAcceleration(nn::hid::Direction* direction, sead::Vector3f* acceleration)
{
    s32 rotated[9];
    s32 rotation[9];
    sead::Vector3f newDown;
    f32 closeness;
    f32 x = acceleration->x;
    f32 y = acceleration->y;
    f32 z = acceleration->z;
    f32 length = __builtin_sqrtf(x * x + y * y + z * z);
    f32 distance = 0.0f;
    if (length == distance) return distance;
    f32 accReviseRange = mAccReviseRange;
    if (length >= 1.0f) {
        f32 highest = accReviseRange + 1.0f;
        if (highest <= length) return distance;
        closeness = -1.0f / accReviseRange * (length - highest);
    } else {
        f32 lowest = 1.0f - accReviseRange;
        if (lowest >= length) return distance;
        closeness = 1.0f / accReviseRange * (length - lowest);
    }
    f32 weight = mAccReviseWeight * (closeness * closeness);
    f32 inverseLength = 1.0f / length;
    f32 downX = x * inverseLength * direction->x.x + y * inverseLength * direction->y.x + z * inverseLength * direction->z.x;
    f32 downY = x * inverseLength * direction->x.y + y * inverseLength * direction->y.y + z * inverseLength * direction->z.y;
    f32 downZ = x * inverseLength * direction->x.z + y * inverseLength * direction->y.z + z * inverseLength * direction->z.z;
    f32 targetX = downX - downX * weight;
    f32 targetY = downY + (-1.0f - downY) * weight;
    newDown.x = targetX;
    f32 targetZ = downZ - downZ * weight;
    newDown.y = targetY;
    newDown.z = targetZ;
    f32 squaredTargetLength = targetX * targetX + targetY * targetY + targetZ * targetZ;
    if (squaredTargetLength == distance) {
        newDown = *&sZeroVector3;
    } else {
        f32 inverseTargetLength = 1.0f / __builtin_sqrtf(squaredTargetLength);
        newDown.x = targetX * inverseTargetLength;
        newDown.y = targetY * inverseTargetLength;
        newDown.z = targetZ * inverseTargetLength;
    }
    f32 newDownX = newDown.x;
    if (newDownX != sZeroVector3.x || newDown.y != sZeroVector3.y || newDown.z != sZeroVector3.z) {
        f32 newDownZ = newDown.z;
        f32 newDownY = newDown.y;
        f32 axisX = downY * newDownZ - downZ * newDownY;
        f32 axisZ = downX * newDownY - downY * newDownX;
        f32 axisY = downZ * newDownX - downX * newDownZ;
        if (__builtin_sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ) != distance) {
            f32 inverseAxisLength = 1.0f / __builtin_sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ);
            f32 x22 = downY * (axisZ * inverseAxisLength) - downZ * (axisY * inverseAxisLength);
            f32 x23 = newDownZ * (axisX * inverseAxisLength) - newDownX * (axisZ * inverseAxisLength);
            f32 x24 = newDownX * (axisY * inverseAxisLength) - newDownY * (axisX * inverseAxisLength);
            f32 x25 = downZ * (axisX * inverseAxisLength) - downX * (axisZ * inverseAxisLength);
            f32 x26 = downX * (axisY * inverseAxisLength) - downY * (axisX * inverseAxisLength);
            f32 x27 = newDownY * (axisZ * inverseAxisLength) - newDownZ * (axisY * inverseAxisLength);
            f32 x28 = axisY * inverseAxisLength * (axisX * inverseAxisLength);
            f32 x29 = axisZ * inverseAxisLength * (axisX * inverseAxisLength);
            field<f32>(rotation, 0x0) = axisX * inverseAxisLength * (axisX * inverseAxisLength) + x27 * x22 + newDownX * downX;
            field<f32>(rotation, 0x4) = x28 + x23 * x22 + downX * newDownY;
            field<f32>(rotation, 0x8) = x29 + x24 * x22 + downX * newDownZ;
            field<f32>(rotation, 0xC) = x28 + x27 * x25 + downY * newDownX;
            f32 x30 = axisZ * inverseAxisLength * (axisY * inverseAxisLength);
            field<f32>(rotation, 0x10) = axisY * inverseAxisLength * (axisY * inverseAxisLength) + x23 * x25 + newDownY * downY;
            field<f32>(rotation, 0x14) = x30 + x24 * x25 + downY * newDownZ;
            field<f32>(rotation, 0x18) = x29 + x27 * x26 + downZ * newDownX;
            field<f32>(rotation, 0x1C) = x30 + x23 * x26 + downZ * newDownY;
            field<f32>(rotation, 0x20) = axisZ * inverseAxisLength * (axisZ * inverseAxisLength) + x24 * x26 + newDownZ * downZ;
        } else {
            copy<5>(rotation, (void*)&sIdentityDirection);
            copy<4>((void*)((s32)rotation + 0x14), (void*)data_00425034);
        }
        f32 x31 = field<f32>(rotation, 0x0);
        f32 x32 = field<f32>(rotation, 0xC);
        f32 x33 = field<f32>(rotation, 0x18);
        field<f32>(rotated, 0x0) = direction->x.x * x31 + direction->x.y * x32 + direction->x.z * x33;
        f32 x34 = field<f32>(rotation, 0x4);
        f32 x35 = field<f32>(rotation, 0x10);
        f32 x36 = field<f32>(rotation, 0x1C);
        field<f32>(rotated, 0x4) = direction->x.x * x34 + direction->x.y * x35 + direction->x.z * x36;
        f32 x37 = field<f32>(rotation, 0x8);
        f32 x38 = field<f32>(rotation, 0x14);
        f32 x39 = field<f32>(rotation, 0x20);
        field<f32>(rotated, 0x8) = direction->x.x * x37 + direction->x.y * x38 + direction->x.z * x39;
        field<f32>(rotated, 0xC) = direction->y.x * x31 + direction->y.y * x32 + direction->y.z * x33;
        field<f32>(rotated, 0x10) = direction->y.x * x34 + direction->y.y * x35 + direction->y.z * x36;
        field<f32>(rotated, 0x14) = direction->y.x * x37 + direction->y.y * x38 + direction->y.z * x39;
        field<f32>(rotated, 0x18) = direction->z.x * x31 + direction->z.y * x32 + direction->z.z * x33;
        field<f32>(rotated, 0x1C) = direction->z.x * x34 + direction->z.y * x35 + direction->z.z * x36;
        field<f32>(rotated, 0x20) = direction->z.x * x37 + direction->z.y * x38 + direction->z.z * x39;
        copy<6>(direction, rotated);
        copy<3>(&direction->z, (void*)((s32)rotated + 0x18));
        nn::hid::normalizeDirection(direction, 2.999f);
        f32 differenceX = downX - newDown.x;
        f32 differenceZ = downZ - newDown.z;
        f32 differenceY = downY - newDown.y;
        distance = __builtin_sqrtf(differenceX * differenceX + differenceY * differenceY + differenceZ * differenceZ);
    }
    return distance;
}
