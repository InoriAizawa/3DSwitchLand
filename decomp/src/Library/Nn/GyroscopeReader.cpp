#include "Input/GyroInput.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::hid::GyroscopeReader::SetZeroDriftMode(const u8& mode)
{
    mZeroDriftMode = mode;
    u8 mode2 = mode;
    if (mode2 == 0) {
        mZeroDriftRadius = 0.02f;
        mZeroDriftCount = 0x64;
        mZeroDriftPower = 0.04f;
        return;
    }
    if (mode2 == 1) {
        mZeroDriftRadius = 0.01f;
        mZeroDriftCount = 0x64;
        mZeroDriftPower = 0.02f;
    } else if (mode2 == 2) {
        mZeroDriftRadius = 0.005f;
        mZeroDriftCount = 0x64;
        mZeroDriftPower = 0.01f;
    }
}

void nn::hid::GyroscopeReader::Initialize()
{
    s32 driftMode[1];
    mIsEnableZeroPlay = false;
    mIsEnableZeroDrift = true;
    mIsEnableAccRevise = true;
    mZeroPlayRadius = 0.005f;
    field<s32>(driftMode, 0x0) = 1;
    SetZeroDriftMode(*(u8*)driftMode);
    mAccReviseWeight = 0.03f;
    mAccReviseRange = 0.4f;
    ResetAxisRotationMatrix();
    mIsEnableAxisRotation = false;
    mAccelerometerReader.DisableAxisRotation();
    mStatus.angle.x = 0.0f;
    mStatus.angle.y = 0.0f;
    mStatus.angle.z = 0.0f;
    copy<5>(&mStatus.direction, (void*)&sIdentityDirection);
    copy<4>(&mStatus.direction.y.z, (void*)data_00425034);
    mBufferedNum = 0;
    mPreviousSpeed = *&sZeroVector3;
    mStatus.speed = mPreviousSpeed;
    s32* historyY = &mHistoryY[254];
    copy<3>((void*)mZeroDrift, (void*)&sZeroVector3);
    mAccReviseEffect = 0.0f;
    mZeroDriftEffect = 0.0f;
    mZeroPlayEffect = 0.0f;
    mMagnification = 1.0f;
    mAxisFactor[2] = 1.0f;
    mAxisFactor[1] = 1.0f;
    mAxisFactor[0] = 1.0f;
    s32* historyX = &mHistoryX[254];
    mHistoryZ[255] = 0;
    mHistoryY[255] = 0;
    s32* historyZ = &mHistoryZ[254];
    s32 i = 0xFF;
    mHistoryX[255] = 0;
    do {
        *historyZ = 0;
        historyZ = &historyZ[-1];
        *historyY = 0;
        historyY = &historyY[-1];
        i--;
        *historyX = 0;
        historyX = &historyX[-1];
    } while (i != 0);
    mHistoryIndex = 0;
    mAngleStep = 0.01f;
    mDegreePerStep = 3.6f;
    mRadianPerStep = 0.06283186f;
    ReadCalibration();
}

void GyroInput::setMagnification(f32 magnification)
{
    mMagnification = magnification;
    mReader->SetMagnification(magnification);
}

void nn::hid::GyroscopeReader::SetMagnification(f32 magnification)
{
    mMagnification = magnification;
}
