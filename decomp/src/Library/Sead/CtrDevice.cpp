#include "Library/Sead/CtrDevice.hpp"

#include "Input/HidDevices.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/AccelerometerReader.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Gyroscope.hpp"
#include "Library/Nn/GyroscopeLowCalibrateParam.hpp"
#include "Library/Nn/GyroscopeLowStatus.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Library/Nn/GyroscopeStatus.hpp"
#include "Library/Nn/PadStickClampMode.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/CtrController.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern bool sIsSelectEnabled;
extern u8 data_00424FD0[];
extern u8 data_00430C7C[];
extern u8 data_00430C90[];

nn::hid::TouchPanel* nn::hid::GetTouchPanel()
{
    return (nn::hid::TouchPanel*)data_00424FD0;
}

bool nn::hid::GyroscopeReader::ReadLatest(nn::hid::GyroscopeStatus* status)
{
    s32 gyroscopeStatus[480];
    s32 b3a0[228];
    if (mBufferedNum != 0) {
        field<s32>(b3a0, 0x38C) = 0;
        constructArray(((nn::hid::GyroscopeStatus*)gyroscopeStatus), (void*)&construct<nn::hid::GyroscopeStatus>, 0x3C, 32);
        Read(((nn::hid::GyroscopeStatus*)gyroscopeStatus), (s32*)((s32)b3a0 + 0x38C), 32);
        s32 bufferedNum = mBufferedNum;
        s32 restNum = 32 - field<s32>(b3a0, 0x38C);
        if (bufferedNum >= restNum) bufferedNum = restNum;
        mBufferedNum = bufferedNum;
        memcpy(&mBuffer[field<s32>(b3a0, 0x38C)], (void*)mBuffer, bufferedNum * 0xF << 2);
        memcpy((void*)mBuffer, ((nn::hid::GyroscopeStatus*)gyroscopeStatus), field<s32>(b3a0, 0x38C) * 0xF << 2);
        mBufferedNum += field<s32>(b3a0, 0x38C);
    } else {
        Read(&mBuffer[0], &mBufferedNum, 32);
    }
    s32 tick = mTick[0];
    if (mTick[1] == -1 && tick == -1) return false;
    copy<7>(status, &mStatus);
    copy<8>(&status->direction.x.y, &mStatus.direction.x.y);
    return true;
}

bool nn::hid::TouchPanelReader::ReadLatest(nn::hid::TouchPanelStatus* status)
{
    s32 readNum;
    s32 index;
    s32 tick[2];
    tick[0] = -1;
    tick[1] = -1;
    index = -1;
    mTouchPanel->mRing->ReadData(status, 1, &readNum, (s32*)tick, &index);
    bool isInitialized = nn::applet::isInitialized();
    if (isInitialized && !nn::applet::isActive()) {
        status->mX = 0;
        status->mY = 0;
        status->mIsTouched = 0;
    }
    return readNum <= 0 ? 0 : 1;
}

bool nn::hid::AccelerometerReader::ReadLatest(nn::hid::AccelerometerStatus* status)
{
    s32 readNum;
    s32 index;
    s32 tick[3];
    tick[0] = -1;
    tick[1] = -1;
    index = -1;
    mAccelerometer->mRing->ReadData(status, 1, &readNum, (s32*)tick, &index);
    if (readNum <= 0) return false;
    s32 newX = nn::hid::filterAccelerometerAxis(status->mX, mLatest.mX, mPlay, mSensitivity);
    status->mX = newX;
    mLatest.mX = newX;
    s32 newY = nn::hid::filterAccelerometerAxis(status->mY, mLatest.mY, mPlay, mSensitivity);
    status->mY = newY;
    mLatest.mY = newY;
    s32 newZ = nn::hid::filterAccelerometerAxis(status->mZ, mLatest.mZ, mPlay, mSensitivity);
    status->mZ = newZ;
    mLatest.mZ = newZ;
    OffsetAndRotate(status);
    return true;
}

void nn::hid::GyroscopeReader::EnableAxisRotation()
{
    mIsEnableAxisRotation = true;
    mAccelerometerReader.mIsEnableAxisRotation = true;
}

void nn::hid::AccelerometerReader::DisableAxisRotation()
{
    mIsEnableAxisRotation = false;
}

void nn::hid::AccelerometerReader::ConvertToAcceleration(sead::Vector3f* accelerations, s32 num, nn::hid::AccelerometerStatus* statuses)
{
    if (num <= 0) return;
    s16* y = &statuses->mY;
    f32* outY = &accelerations->y;
    s16* z = &statuses->mZ;
    f32* outZ = &accelerations->z;
    do {
        s16 x = statuses->mX;
        statuses = (nn::hid::AccelerometerStatus*)((u8*)statuses + 0x6);
        num--;
        accelerations->x = (f32)x * 0.001953125f;
        s16 p5 = *y;
        y = &y[3];
        accelerations = (sead::Vector3f*)((u8*)accelerations + 0xC);
        *outY = (f32)p5 * 0.001953125f;
        s16 p32 = *z;
        z = &z[3];
        outY = &outY[3];
        f32* p6 = outZ;
        outZ = &outZ[3];
        *p6 = (f32)p32 * 0.001953125f;
    } while (num != 0);
}

void nn::hid::GyroscopeReader::SetAxisRotationMatrix(const sead::Matrix34f& mtx)
{
    copy<4>(&mAxisRotationMtx, &mtx);
    copy<4>((void*)mAxisRotationMtx.m[1], (void*)mtx.m[1]);
    copy<4>((void*)mAxisRotationMtx.m[2], (void*)mtx.m[2]);
    mAccelerometerReader.SetAxisRotationMatrix(mtx);
}

void nn::hid::AccelerometerReader::SetAxisRotationMatrix(const sead::Matrix34f& mtx)
{
    copy<4>(&mAxisRotationMtx, &mtx);
    copy<4>((void*)mAxisRotationMtx.m[1], (void*)mtx.m[1]);
    copy<4>((void*)mAxisRotationMtx.m[2], (void*)mtx.m[2]);
}

void nn::hid::AccelerometerReader::ResetAxisRotationMatrix()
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
    copy<5>(&mAxisRotationMtx, (void*)&sIdentityMtx34);
    copy<5>(&mAxisRotationMtx.m[1][1], (void*)data_00430C7C);
    copy<2>(&mAxisRotationMtx.m[2][2], (void*)data_00430C90);
}

void nn::hid::AccelerometerReader::Read(nn::hid::AccelerometerStatus* statuses, s32* readNum, s32 bufferNum)
{
    sead::Vector3f vector;
    mAccelerometer->mRing->ReadData(statuses, bufferNum, readNum, &mTick[0], &mIndex);
    s32 readNum2 = *readNum;
    s32 index = readNum2 - 1;
    if (readNum2 - 1 >= 0) {
        do {
            nn::hid::AccelerometerStatus* accelerometerStatus = &statuses[index];
            s32 newX = nn::hid::filterAccelerometerAxis(accelerometerStatus->mX, mLatest.mX, mPlay, mSensitivity);
            accelerometerStatus->mX = newX;
            mLatest.mX = newX;
            s32 newY = nn::hid::filterAccelerometerAxis(accelerometerStatus->mY, mLatest.mY, mPlay, mSensitivity);
            accelerometerStatus->mY = newY;
            mLatest.mY = newY;
            s32 newZ = nn::hid::filterAccelerometerAxis(accelerometerStatus->mZ, mLatest.mZ, mPlay, mSensitivity);
            accelerometerStatus->mZ = newZ;
            mLatest.mZ = newZ;
            if (mIsEnableOffset) {
                accelerometerStatus->mX = (u16)accelerometerStatus->mX - (u16)mOffset.mX;
                accelerometerStatus->mY = (u16)accelerometerStatus->mY - (u16)mOffset.mY;
                accelerometerStatus->mZ = (u16)accelerometerStatus->mZ - (u16)mOffset.mZ;
            }
            if (mIsEnableAxisRotation && (bits(mAxisRotationMtx.m[0][0]) != 0x3F800000 || mAxisRotationMtx.m[0][1] != 0.0f || mAxisRotationMtx.m[0][2] != 0.0f || mAxisRotationMtx.m[0][3] != 0.0f || mAxisRotationMtx.m[1][0] != 0.0f || bits(mAxisRotationMtx.m[1][1]) != 0x3F800000 || mAxisRotationMtx.m[1][2] != 0.0f || mAxisRotationMtx.m[1][3] != 0.0f || mAxisRotationMtx.m[2][0] != 0.0f || mAxisRotationMtx.m[2][1] != 0.0f || bits(mAxisRotationMtx.m[2][2]) != 0x3F800000 || mAxisRotationMtx.m[2][3] != 0.0f)) {
                f32 x = (f32)accelerometerStatus->mY;
                f32 x2 = (f32)accelerometerStatus->mZ;
                vector.x = (f32)accelerometerStatus->mX;
                vector.y = x;
                vector.z = x2;
                nn::math::VEC3Transform(&vector, &mAxisRotationMtx, &vector);
                accelerometerStatus->mX = toInt(vector.x);
                accelerometerStatus->mY = toInt(vector.y);
                accelerometerStatus->mZ = toInt(vector.z);
            }
            index--;
        } while (index >= 0);
    }
}

void nn::hid::AccelerometerReader::OffsetAndRotate(nn::hid::AccelerometerStatus* status)
{
    sead::Vector3f vector;
    if (mIsEnableOffset) {
        status->mX = (u16)status->mX - (u16)mOffset.mX;
        status->mY = (u16)status->mY - (u16)mOffset.mY;
        status->mZ = (u16)status->mZ - (u16)mOffset.mZ;
    }
    if (mIsEnableAxisRotation && (bits(mAxisRotationMtx.m[0][0]) != 0x3F800000 || mAxisRotationMtx.m[0][1] != 0.0f || mAxisRotationMtx.m[0][2] != 0.0f || mAxisRotationMtx.m[0][3] != 0.0f || mAxisRotationMtx.m[1][0] != 0.0f || bits(mAxisRotationMtx.m[1][1]) != 0x3F800000 || mAxisRotationMtx.m[1][2] != 0.0f || mAxisRotationMtx.m[1][3] != 0.0f || mAxisRotationMtx.m[2][0] != 0.0f || mAxisRotationMtx.m[2][1] != 0.0f || bits(mAxisRotationMtx.m[2][2]) != 0x3F800000 || mAxisRotationMtx.m[2][3] != 0.0f)) {
        f32 x = (f32)status->mY;
        f32 x2 = (f32)status->mZ;
        vector.x = (f32)status->mX;
        vector.y = x;
        vector.z = x2;
        nn::math::VEC3Transform(&vector, &mAxisRotationMtx, &vector);
        status->mX = toInt(vector.x);
        status->mY = toInt(vector.y);
        status->mZ = toInt(vector.z);
    }
}

nn::hid::AccelerometerReader::AccelerometerReader(s32 accelerometer)
{
    s32 readNum;
    nn::hid::AccelerometerStatus firstStatus;
    mAccelerometer = (nn::hid::Accelerometer*)accelerometer;
    mPlay = 0;
    mSensitivity = 128;
    mIsEnableOffset = false;
    mIsEnableAxisRotation = false;
    mIndex = -1;
    mTick[0] = -1;
    mTick[1] = -1;
    nn::hid::Ipc::EnableAccelerometer();
    mLatest.mX = 0;
    mLatest.mY = 0;
    mLatest.mZ = 0;
    mOffset.mX = 0;
    mOffset.mY = 0;
    mOffset.mZ = 0;
    ResetAxisRotationMatrix();
    mIsEnableOffset = false;
    mIsEnableAxisRotation = false;
    Read(&firstStatus, &readNum, 1);
}

nn::hid::Pad* nn::hid::GetPad()
{
    return (nn::hid::Pad*)&sHidDevices;
}

s32 nn::hid::Ipc::EnableAccelerometer()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x110000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::hid::Ipc::GetGyroscopeLowCalibrateParam(nn::hid::GyroscopeLowCalibrateParam* param)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x160000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) {
        memcpy(param, (void*)(tls() + 0x88), 0x12);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::hid::Ipc::GetGyroscopeLowRawToDpsCoefficient(f32* coefficient)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x150000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) {
        *coefficient = field<f32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

bool nn::hid::PadReader::ReadLatest(nn::hid::PadStatus* status)
{
    s32 readNum;
    s32 index;
    s32 tick[2];
    tick[0] = -1;
    tick[1] = -1;
    index = -1;
    if (mMinOfStickClampCircle < 0x28) mMinOfStickClampCircle = 0x28;
    if (mMinOfStickClampCross < 0x24) mMinOfStickClampCross = 0x24;
    if (mMaxOfStickClampCircle > 0x91) mMaxOfStickClampCircle = 0x91;
    if (mMaxOfStickClampCross > 0x91) mMaxOfStickClampCross = 0x91;
    if (mMaxOfStickClampMinimum > 0x91) mMaxOfStickClampMinimum = 0x91;
    mPad->mRing->ReadData(status, 1, &readNum, (s32*)tick, &index);
    if (readNum <= 0) return false;
    PadStickClampMode stickClampMode = mStickClampMode;
    if (stickClampMode == cPadStickClampMode_Circle) {
        nn::hid::ClampStickCircle(&status->mStickX, &status->mStickY, status->mStickX, status->mStickY, mMinOfStickClampCircle, mMaxOfStickClampCircle);
    } else if (stickClampMode == cPadStickClampMode_Cross) {
        nn::hid::ClampStickCross(&status->mStickX, &status->mStickY, status->mStickX, status->mStickY, mMinOfStickClampCross, mMaxOfStickClampCross);
    } else if (stickClampMode == cPadStickClampMode_Minimum) {
        nn::hid::ClampStickMinimum(&status->mStickX, &status->mStickY, status->mStickX, status->mStickY, mMinOfStickClampMinimum, mMaxOfStickClampMinimum);
    }
    if (mIsFirstRead) {
        mLatestHold = status->mHold;
        mIsFirstRead = false;
    }
    s32 hold = status->mHold & ~0x2000;
    status->mHold = hold;
    s32 latestHold = mLatestHold;
    status->mTrigger = (hold ^ latestHold) & ~latestHold;
    status->mRelease = mLatestHold & ~hold;
    if (nn::applet::isInitialized() && !nn::applet::isActive()) {
        status->mHold = 0;
        status->mTrigger = 0;
        status->mRelease = 0;
        status->mStickX = 0;
        status->mStickY = 0;
    }
    mLatestHold = status->mHold;
    if (!sIsSelectEnabled) nn::hid::replaceSelectWithStart(status);
    return true;
}

nn::hid::PadReader::PadReader(nn::hid::Pad* pad)
{
    mPad = pad;
    mIndex = -1;
    mMinOfStickClampCircle = 0x28;
    mMinOfStickClampCross = 0x24;
    mMinOfStickClampMinimum = 0x28;
    mMaxOfStickClampCircle = 0x91;
    mMaxOfStickClampCross = 0x91;
    mMaxOfStickClampMinimum = 0x91;
    mIsFirstRead = true;
    mStickClampMode = cPadStickClampMode_Circle;
    mThreshold = 0x8D;
    mScale = 1.5f;
    mStickRange = 141.0f;
    mStickRangeChange = 0.0f;
    mPreviousStickLength = 0.0f;
    mPreviousStickLengthChange = 0.0f;
    mTick[0] = -1;
    mTick[1] = -1;
}

s32 nn::hid::filterAccelerometerAxis(s32 value, s32 previous, s32 play, s32 sensitivity)
{
    s32 filtered = previous;
    if (value - previous >= -play) {
        if (value - previous > play) return (s16)(filtered + ((value - previous - play) * sensitivity >> 7));
    } else {
        filtered = (s16)(filtered + ((value - previous + play) * sensitivity >> 7));
    }
    return filtered;
}

void nn::math::VEC3Transform(sead::Vector3f* out, sead::Matrix34f* mtx, sead::Vector3f* vec)
{
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 x2 = mtx->m[1][3] + mtx->m[1][0] * x + mtx->m[1][1] * y + mtx->m[1][2] * z;
    f32 x3 = mtx->m[2][3] + mtx->m[2][0] * x + mtx->m[2][1] * y + mtx->m[2][2] * z;
    out->x = mtx->m[0][3] + mtx->m[0][0] * x + mtx->m[0][1] * y + mtx->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void nn::hid::GyroscopeReader::Read(nn::hid::GyroscopeStatus* statuses, s32* readNum, s32 bufferNum)
{
    sead::Vector3f acceleration;
    sead::Vector3f axisValues;
    nn::hid::AccelerometerStatus accelerometerStatus;
    s32 lowReadNum;
    s32 lowStatuses[54];
    s32 tickHigh;
    f64 x;
    s32 wantedNum = 32;
    lowReadNum = 0;
    if (mIsFirstRead) {
        s32 tickLow = ::svc<0x28, 0x0>(tickHigh);
        s32 sGyroscopeReadyTickLow2 = sGyroscopeReadyTickLow;
        s32 v4 = tickHigh - sGyroscopeReadyTickHigh - (((u32)tickLow >= (u32)sGyroscopeReadyTickLow2) ^ 1);
        s32 v5 = (s32)(((s64)((u64)(u32)(tickLow - sGyroscopeReadyTickLow2) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
        s32 v6 = (s32)((s64)((u64)(u32)3 * (u32)(tickLow - sGyroscopeReadyTickLow2)));
        s32 v7 = (s32)((s64)((u64)(u32)v4 * (u32)(s32)(s32)0xBAD34AEE));
        s32 v8 = v7 + v6 + v5;
        s32 v9 = v4 * 0 + ((v4 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v4 * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + ((tickLow - sGyroscopeReadyTickLow2) * 0 + (s32)(((s64)((u64)(u32)3 * (u32)(tickLow - sGyroscopeReadyTickLow2))) >> 32))) + ((u32)(v7 + v6) < (u32)v6) + (s32)((s64)v4 * 3) + ((u32)(v7 + v6) < (u32)0) + ((u32)(v7 + v6 + v5) < (u32)v5);
        s32 v10 = (s32)(join(v8, v9) / join(0xF4240, 0));
        s32 v11 = (s32)((join(v8, v9) / join(0xF4240, 0)) >> 32);
        s32 sampleNum = (s32)(join(v10, v11) / join(0x64, 0)) + 1;
        if (v11 - (((u32)v10 >= 0) ^ 1) < 0 || sampleNum <= 0) {
            *readNum = 0;
            return;
        }
        if (sampleNum < 32) wantedNum = sampleNum;
        mIsFirstRead = false;
    }
    nn::hid::GyroscopeLowLifoRing* ring = mGyroscope->mRing;
    acceleration.x = flt((s32)mTick);
    acceleration.y = flt((s32)&mIndex);
    ring->ReadData((nn::hid::GyroscopeLowStatus*)lowStatuses, wantedNum, &lowReadNum, (s32*)bits(acceleration.x), (s32*)bits(acceleration.y));
    s32 newNum = lowReadNum;
    nn::hid::GyroscopeStatus* gyroscopeStatus = &mStatus;
    if (newNum > 0) {
        s32 index = newNum - 1;
        mZeroPlayEffect = 1.0f;
        mZeroDriftEffect = 1.0f;
        field<s32>(lowStatuses, 0xD4) = (s32)&mPreviousSpeed;
        field<s32>(lowStatuses, 0xD0) = (s32)&mZeroDrift[1];
        field<s32>(lowStatuses, 0xCC) = (s32)&mStatus.speed.y;
        field<s32>(lowStatuses, 0xC8) = (s32)mHistoryZ;
        field<s32>(lowStatuses, 0xC4) = (s32)&mZeroDrift[2];
        field<s32>(lowStatuses, 0xC0) = (s32)&mStatus.speed.z;
        do {
            s32 lowStatus = (s32)lowStatuses + index * 6;
            copy<3>((void*)field<s32>(lowStatuses, 0xD4), gyroscopeStatus);
            mHistoryIndex = (u8)(mHistoryIndex + 1);
            x = ((f64)field<s16>(lowStatus, 0x0) - (f64)mZeroOffset.x) * mRawScale[0] * (f64)mAxisFactor[0];
            acceleration.x = flt(x < 0.0 ? (s32)(x - 0.5) : (s32)(x + 0.5));
            acceleration.y = flt((s32)mHistoryX);
            UpdateAxisSpeed(&mStatus.speed.x, (s32*)&axisValues.z, &mZeroDrift[0], mSpeedScale.x, bits(acceleration.x), (s32*)bits(acceleration.y));
            f64 x6 = ((f64)field<s16>(lowStatus, 0x2) - (f64)mZeroOffset.y) * mRawScale[1] * (f64)mAxisFactor[1];
            acceleration.x = flt(x6 < 0.0 ? (s32)(x6 - 0.5) : (s32)(x6 + 0.5));
            acceleration.y = flt((s32)mHistoryY);
            UpdateAxisSpeed((f32*)field<s32>(lowStatuses, 0xCC), (s32*)&axisValues.y, (f32*)field<s32>(lowStatuses, 0xD0), mSpeedScale.y, bits(acceleration.x), (s32*)bits(acceleration.y));
            f64 x11 = ((f64)field<s16>(lowStatus, 0x4) - (f64)mZeroOffset.z) * mRawScale[2] * (f64)mAxisFactor[2];
            f32 x12 = field<f32>(lowStatuses, 0xC8);
            f32* p = (f32*)field<s32>(lowStatuses, 0xC0);
            acceleration.x = flt(x11 < 0.0 ? (s32)(x11 - 0.5) : (s32)(x11 + 0.5));
            acceleration.y = x12;
            UpdateAxisSpeed(p, (s32*)&axisValues, (f32*)field<s32>(lowStatuses, 0xC4), mSpeedScale.z, bits(acceleration.x), (s32*)bits(acceleration.y));
            if (mIsEnableAxisRotation && (bits(mAxisRotationMtx.m[0][0]) != 0x3F800000 || mAxisRotationMtx.m[0][1] != 0.0f || mAxisRotationMtx.m[0][2] != 0.0f || mAxisRotationMtx.m[0][3] != 0.0f || mAxisRotationMtx.m[1][0] != 0.0f || bits(mAxisRotationMtx.m[1][1]) != 0x3F800000 || mAxisRotationMtx.m[1][2] != 0.0f || mAxisRotationMtx.m[1][3] != 0.0f || mAxisRotationMtx.m[2][0] != 0.0f || mAxisRotationMtx.m[2][1] != 0.0f || bits(mAxisRotationMtx.m[2][2]) != 0x3F800000 || mAxisRotationMtx.m[2][3] != 0.0f)) nn::math::VEC3Transform(&mStatus.speed, &mAxisRotationMtx, &mStatus.speed);
            mSpeedChange.x = mStatus.speed.x - mPreviousSpeed.x;
            mSpeedChange.y = mStatus.speed.y - mPreviousSpeed.y;
            mSpeedChange.z = mStatus.speed.z - mPreviousSpeed.z;
            s32 steadyNumX = bits(axisValues.z);
            s32 steadyNumY = bits(axisValues.y);
            if (steadyNumX >= steadyNumY) {
                if (bits(axisValues.x) > steadyNumY) axisValues.x = flt(steadyNumY);
            } else if (bits(axisValues.x) > steadyNumX) {
                axisValues.x = flt(steadyNumX);
            }
            f32 x21 = (f32)(bits(axisValues.x) - 1) / (f32)(mZeroDriftCount - 1);
            f32 zeroDriftEffect = mZeroDriftEffect;
            if (zeroDriftEffect < x21) x21 = zeroDriftEffect;
            mZeroDriftEffect = x21;
            f32 angleStep = mAngleStep;
            mStatus.angle.x = mStatus.angle.x + angleStep * mStatus.speed.x;
            mStatus.angle.y = mStatus.angle.y + angleStep * mStatus.speed.y;
            mStatus.angle.z = mStatus.angle.z + angleStep * mStatus.speed.z;
            UpdateDirection();
            if (index < bufferNum) {
                nn::hid::GyroscopeStatus* gyroscopeStatus2 = &statuses[index];
                copy<6>(gyroscopeStatus2, gyroscopeStatus);
                sead::Vector3f* vector3f = &gyroscopeStatus->direction.z;
                copy<6>(&gyroscopeStatus2->direction, &gyroscopeStatus->direction);
                gyroscopeStatus = (nn::hid::GyroscopeStatus*)((u8*)vector3f + -0x30);
                gyroscopeStatus2->direction.z = *vector3f;
            }
            index--;
        } while ((u32)(index + 1) >= 1);
        s32 resultNum = lowReadNum;
        if (resultNum > bufferNum) resultNum = bufferNum;
        *readNum = resultNum;
        if (!mIsEnableAccRevise || !mUsedAccelerometerReader->ReadLatest(&accelerometerStatus)) {
            mAccReviseEffect = 0.0f;
            return;
        }
        mUsedAccelerometerReader->ConvertToAcceleration(&axisValues, 1, &accelerometerStatus);
        f32 y2 = axisValues.y;
        f32 z2 = axisValues.z;
        acceleration.x = axisValues.x;
        acceleration.y = y2;
        acceleration.z = z2;
        mAccReviseEffect = ReviseDirectionByAcceleration(&mStatus.direction, &acceleration);
        if (bufferNum <= 0) return;
    } else {
        *readNum = 0;
        if (bufferNum <= 0) return;
    }
    copy<12>(statuses, gyroscopeStatus);
    statuses->direction.z = gyroscopeStatus->direction.z;
}

s32 nn::hid::ClampStickCross(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    s32 clampedX;
    s32 clampedY;
    s32 length;
    if (x >= 0) {
        if (x > min) {
            clampedX = x - min;
            goto LF;
        }
    } else if (-x > min) {
        clampedX = x + min;
        goto LF;
    }
    clampedX = 0;
LF:;
    if (y >= 0) {
        if (y > min) {
            clampedY = y - min;
            goto L1A;
        }
    } else if (-y > min) {
        clampedY = y + min;
        goto L1A;
    }
    clampedY = 0;
L1A:;
    s32 squaredLength = clampedY * clampedY + clampedX * clampedX;
    if ((max - min) * (max - min) <= squaredLength) {
        if (squaredLength << 0xE <= 0) {
            length = 0;
        } else {
            s32 root = 1;
            s32 v6 = squaredLength << 0xE;
            if (squaredLength << 0xE > 1) {
                do {
                    root <<= 1;
                    v6 >>= 1;
                } while (root < v6);
            }
            do {
                length = root;
                root = (squaredLength << 0xE) / root + root >> 1;
            } while (root < length);
        }
        s32 range = (max - min) * 128;
        clampedX = (s16)(clampedX * range / length);
        clampedY = (s16)(clampedY * range / length);
    }
    *outX = clampedX;
    *outY = clampedY;
    return (s16)(max - min);
}

s32 nn::hid::ClampStickCircle(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    s32 length;
    s32 scaledLength;
    s32 clampedLength;
    s32 squaredLength = y * y + x * x;
    if (min * min >= squaredLength) {
        *outY = 0;
        *outX = 0;
        return 0;
    }
    if (squaredLength << 0xE <= 0) {
        length = 0;
    } else {
        s32 root = 1;
        s32 v4 = squaredLength << 0xE;
        if (squaredLength << 0xE > 1) {
            do {
                root <<= 1;
                v4 >>= 1;
            } while (root < v4);
        }
        do {
            length = root;
            root = (squaredLength << 0xE) / root + root >> 1;
        } while (root < length);
    }
    s32 v5 = length;
    if (max * max > squaredLength) {
        scaledLength = length - (min << 7);
        clampedLength = (length >> 7) - min;
    } else {
        clampedLength = max - min;
        scaledLength = clampedLength << 7;
    }
    *outX = x * scaledLength / v5;
    *outY = y * scaledLength / length;
    return (s16)clampedLength;
}

void nn::hid::ClampStickMinimum(s16* outX, s16* outY, s32 x, s32 y, s32 min, s32 max)
{
    f32 squaredLength = (f32)(y * y + x * x);
    if (squaredLength != 0.0f) {
        f32 edgeY = -36.0f;
        f32 edgeX = 36.0f;
        if (x * x <= y * y) {
            if (y >= 0) edgeY = edgeX;
            edgeX = edgeY * (f32)x / (f32)y;
        } else if (x >= 0) {
            edgeY = edgeX * (f32)y / (f32)x;
        } else {
            edgeX = edgeY;
            edgeY *= (f32)y / (f32)x;
        }
        f32 squaredMin = edgeX * edgeX + edgeY * edgeY;
        if (!(squaredMin < 1600.0f)) squaredMin = 1600.0f;
        if (!(squaredLength < squaredMin)) {
            f32 wholeRange = (f32)max - __builtin_sqrtf(squaredMin);
            f32 overLength = __builtin_sqrtf(squaredLength) - __builtin_sqrtf(squaredMin);
            f32 range = (f32)(max - 0x28);
            f32 scaledX = (f32)x * range;
            if (squaredLength >= (f32)(max * max)) {
                *outX = toInt(scaledX / __builtin_sqrtf(squaredLength));
                *outY = toInt((f32)y * range / __builtin_sqrtf(squaredLength));
                return;
            }
            f32 divisor = wholeRange * __builtin_sqrtf(squaredLength);
            *outX = toInt(scaledX * overLength / divisor);
            *outY = toInt((f32)y * range * overLength / divisor);
            return;
        }
    }
    *outX = 0;
    *outY = 0;
}

// The Select button counts as Start unless somebody wants to tell them apart.
void nn::hid::replaceSelectWithStart(nn::hid::PadStatus* status)
{
    s32 newTrigger;
    u32 trigger = status->mTrigger;
    s32 v = 0;
    s32 v2 = 0xC & ~trigger;
    if (v2 != 0) {
        v = (v != 0);
        v2 = trigger & 4;
        if (v2 != 0) {
            v = (v != 0);
            v2 = status->mHold & 8;
            if (v2 == 0) goto L12;
        }
        v = (v != 0);
        v2 = trigger & 8;
        if (v2 != 0) {
            v = (v != 0);
            v2 = status->mHold & 4;
            if (v2 == 0) goto L12;
        }
        newTrigger = trigger & ~8;
        goto L15;
    }
L12:;
    newTrigger = trigger | 8;
L15:;
    status->mTrigger = newTrigger;
    u32 release = status->mRelease;
    status->mRelease = (s32)(0xC & ~release) != 0 && ((s32)(release & 4) == 0 || (s32)(status->mHold & 8) != 0) && ((s32)(release & 8) == 0 || (s32)(status->mHold & 4) != 0) ? (s32)(release & ~8) : (s32)(release | 8);
    u32 hold = status->mHold;
    if ((s32)(hold & 4) != 0) status->mHold = hold & ~4 | 8;
    status->mTrigger &= ~4;
    status->mRelease &= ~4;
}

// Gives the statuses that are newer than the reader's tick and index, newest first, seven at most, and moves both on.
void nn::hid::PadLifoRing::ReadData(nn::hid::PadStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index)
{
    s32 newNum;
    s32 num = bufferNum;
    s32 index2 = *index;
    if (index2 >= 8) *index = index2 - (index2 + ((u32)(index2 >> 0x1F) >> 0x1D) & ~7);
    if (mIndex < 0 || num <= 0) {
        *readNum = 0;
        return;
    }
    s32 tick2 = tick[1];
    s32 v2 = *tick;
    s32 previousTickLow = mPreviousTickLow;
    s32 previousTickHigh = mPreviousTickHigh;
    if (tick2 - (((u32)v2 >= 0) ^ 1) >= 0) {
        s32 tick3 = tick[1];
        s32 v3 = *tick;
        if (tick3 - previousTickHigh - (((u32)v3 >= (u32)previousTickLow) ^ 1) >= 0) {
            s32 tickHigh = mTickHigh;
            s32 tick4 = tick[1];
            s32 v4 = *tick;
            s32 v5 = mTickLow;
            if (tick4 - tickHigh - (((u32)v4 >= (u32)v5) ^ 1) >= 0) {
                newNum = mIndex - *index;
                goto L3F;
            }
            s32 previousTickHigh2 = mPreviousTickHigh;
            s32 v7 = mPreviousTickLow;
            newNum = (previousTickHigh2 - (((u32)v7 >= 0) ^ 1) >= 0 ? 7 - *index : 0) + mIndex + 1;
            *readNum = newNum;
            if (newNum <= 8) goto L3F;
        }
    } else if (previousTickHigh - (((u32)previousTickLow >= 0) ^ 1) < 0) {
        newNum = mIndex + 1;
        goto L3F;
    }
    newNum = 8;
L3F:;
    if (newNum < num) num = newNum;
    *readNum = newNum;
    *readNum = num;
    if (num >= 8) *readNum = 7;
    s32 latestIndex = mIndex;
    s32 i = 0;
    if (*readNum > 0) {
        do {
            s32 v8 = latestIndex - i + 8;
            s32 entry = (s32)((u8*)this + v8 * 16 - (v8 + ((u32)(v8 >> 0x1F) >> 0x1D) & ~7) * 16);
            nn::hid::PadStatus* padStatus = &statuses[i];
            padStatus->mHold = field<s32>(entry, 0x28);
            padStatus->mTrigger = field<s32>(entry, 0x2C);
            padStatus->mRelease = field<s32>(entry, 0x30);
            padStatus->mStickX = field<u16>(entry, 0x34);
            i++;
            padStatus->mStickY = field<u16>(entry, 0x36);
        } while (*readNum > i);
    }
    copy<2>(tick, this);
    *index = latestIndex;
}

void nn::hid::TouchPanelLifoRing::ReadData(nn::hid::TouchPanelStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index)
{
    s32 newNum;
    s32 num = bufferNum;
    s32 index2 = *index;
    if (index2 >= 8) *index = index2 - (index2 + ((u32)(index2 >> 0x1F) >> 0x1D) & ~7);
    if (mIndex < 0 || num <= 0) {
        *readNum = 0;
        return;
    }
    s32 tick2 = tick[1];
    s32 v2 = *tick;
    s32 previousTickLow = mPreviousTickLow;
    s32 previousTickHigh = mPreviousTickHigh;
    if (tick2 - (((u32)v2 >= 0) ^ 1) >= 0) {
        s32 tick3 = tick[1];
        s32 v3 = *tick;
        if (tick3 - previousTickHigh - (((u32)v3 >= (u32)previousTickLow) ^ 1) >= 0) {
            s32 tickHigh = mTickHigh;
            s32 tick4 = tick[1];
            s32 v4 = *tick;
            s32 v5 = mTickLow;
            if (tick4 - tickHigh - (((u32)v4 >= (u32)v5) ^ 1) >= 0) {
                newNum = mIndex - *index;
                goto L3F;
            }
            s32 previousTickHigh2 = mPreviousTickHigh;
            s32 v7 = mPreviousTickLow;
            newNum = (previousTickHigh2 - (((u32)v7 >= 0) ^ 1) >= 0 ? 7 - *index : 0) + mIndex + 1;
            *readNum = newNum;
            if (newNum <= 8) goto L3F;
        }
    } else if (previousTickHigh - (((u32)previousTickLow >= 0) ^ 1) < 0) {
        newNum = mIndex + 1;
        goto L3F;
    }
    newNum = 8;
L3F:;
    if (newNum < num) num = newNum;
    *readNum = newNum;
    *readNum = num;
    if (num >= 8) *readNum = 7;
    s32 latestIndex = mIndex;
    s32 i = 0;
    if (*readNum > 0) {
        do {
            s32 v8 = latestIndex - i + 8;
            s32 entry = (s32)((u8*)this + v8 * 8 - (v8 + ((u32)(v8 >> 0x1F) >> 0x1D) & ~7) * 8);
            nn::hid::TouchPanelStatus* touchPanelStatus = &statuses[i];
            touchPanelStatus->mX = field<u16>(entry, 0x20);
            touchPanelStatus->mY = field<u16>(entry, 0x22);
            i++;
            touchPanelStatus->mIsTouched = field<u8>(entry, 0x24);
        } while (*readNum > i);
    }
    copy<2>(tick, this);
    *index = latestIndex;
}

void nn::hid::GyroscopeLowLifoRing::ReadData(nn::hid::GyroscopeLowStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index)
{
    s32 newNum;
    s32 num = bufferNum;
    s32 index2 = *index;
    if (index2 >= 32) *index = index2 - (index2 + ((u32)(index2 >> 0x1F) >> 0x1B) & ~0x1F);
    if (mIndex < 0 || num <= 0) {
        *readNum = 0;
        return;
    }
    s32 tick2 = tick[1];
    s32 v2 = *tick;
    s32 previousTickLow = mPreviousTickLow;
    s32 previousTickHigh = mPreviousTickHigh;
    if (tick2 - (((u32)v2 >= 0) ^ 1) >= 0) {
        s32 tick3 = tick[1];
        s32 v3 = *tick;
        if (tick3 - previousTickHigh - (((u32)v3 >= (u32)previousTickLow) ^ 1) >= 0) {
            s32 tickHigh = mTickHigh;
            s32 tick4 = tick[1];
            s32 v4 = *tick;
            s32 v5 = mTickLow;
            if (tick4 - tickHigh - (((u32)v4 >= (u32)v5) ^ 1) >= 0) {
                newNum = mIndex - *index;
                goto L3F;
            }
            s32 previousTickHigh2 = mPreviousTickHigh;
            s32 v7 = mPreviousTickLow;
            newNum = (previousTickHigh2 - (((u32)v7 >= 0) ^ 1) >= 0 ? 0x1F - *index : 0) + mIndex + 1;
            *readNum = newNum;
            if (newNum <= 32) goto L3F;
        }
    } else if (previousTickHigh - (((u32)previousTickLow >= 0) ^ 1) < 0) {
        newNum = mIndex + 1;
        goto L3F;
    }
    newNum = 32;
L3F:;
    if (newNum < num) num = newNum;
    *readNum = newNum;
    *readNum = num;
    if (num >= 32) *readNum = 0x1F;
    s32 latestIndex = mIndex;
    s32 i = 0;
    if (*readNum > 0) {
        do {
            s32 v8 = latestIndex - i + 32;
            s32 v9 = v8 - (v8 + ((u32)(v8 >> 0x1F) >> 0x1B) & ~0x1F);
            s32 entry = (s32)((u8*)this + v9 * 6);
            nn::hid::GyroscopeLowStatus* gyroscopeLowStatus = &statuses[i];
            gyroscopeLowStatus->mX = field<u16>(entry, 0x20);
            gyroscopeLowStatus->mY = field<u16>(entry, 0x22);
            i++;
            gyroscopeLowStatus->mZ = field<u16>(entry, 0x24);
        } while (*readNum > i);
    }
    copy<2>(tick, this);
    *index = latestIndex;
}

void nn::hid::AccelerometerLifoRing::ReadData(nn::hid::AccelerometerStatus* statuses, s32 bufferNum, s32* readNum, s32* tick, s32* index)
{
    s32 newNum;
    s32 num = bufferNum;
    s32 index2 = *index;
    if (index2 >= 8) *index = index2 - (index2 + ((u32)(index2 >> 0x1F) >> 0x1D) & ~7);
    if (mIndex < 0 || num <= 0) {
        *readNum = 0;
        return;
    }
    s32 tick2 = tick[1];
    s32 v2 = *tick;
    s32 previousTickLow = mPreviousTickLow;
    s32 previousTickHigh = mPreviousTickHigh;
    if (tick2 - (((u32)v2 >= 0) ^ 1) >= 0) {
        s32 tick3 = tick[1];
        s32 v3 = *tick;
        if (tick3 - previousTickHigh - (((u32)v3 >= (u32)previousTickLow) ^ 1) >= 0) {
            s32 tickHigh = mTickHigh;
            s32 tick4 = tick[1];
            s32 v4 = *tick;
            s32 v5 = mTickLow;
            if (tick4 - tickHigh - (((u32)v4 >= (u32)v5) ^ 1) >= 0) {
                newNum = mIndex - *index;
                goto L3F;
            }
            s32 previousTickHigh2 = mPreviousTickHigh;
            s32 v7 = mPreviousTickLow;
            newNum = (previousTickHigh2 - (((u32)v7 >= 0) ^ 1) >= 0 ? 7 - *index : 0) + mIndex + 1;
            *readNum = newNum;
            if (newNum <= 8) goto L3F;
        }
    } else if (previousTickHigh - (((u32)previousTickLow >= 0) ^ 1) < 0) {
        newNum = mIndex + 1;
        goto L3F;
    }
    newNum = 8;
L3F:;
    if (newNum < num) num = newNum;
    *readNum = newNum;
    *readNum = num;
    if (num >= 8) *readNum = 7;
    s32 latestIndex = mIndex;
    s32 i = 0;
    if (*readNum > 0) {
        do {
            s32 v8 = latestIndex - i + 8;
            s32 v9 = v8 - (v8 + ((u32)(v8 >> 0x1F) >> 0x1D) & ~7);
            s32 entry = (s32)((u8*)this + v9 * 6);
            nn::hid::AccelerometerStatus* accelerometerStatus = &statuses[i];
            accelerometerStatus->mX = field<u16>(entry, 0x20);
            accelerometerStatus->mY = field<u16>(entry, 0x22);
            i++;
            accelerometerStatus->mZ = field<u16>(entry, 0x24);
        } while (*readNum > i);
    }
    copy<2>(tick, this);
    *index = latestIndex;
}

void sead::CtrDevice::calc()
{
    s32 newFlags;
    bool isPadRead = mPadReader->ReadLatest(&mPadStatus);
    u32 readFlags = mReadFlags;
    mReadFlags = isPadRead ? (s32)(readFlags | 1) : (s32)(readFlags & ~1);
    bool isTouchPanelRead = mTouchPanelReader->ReadLatest(&mTouchPanelStatus);
    u32 readFlags2 = mReadFlags;
    mReadFlags = isTouchPanelRead ? (s32)(readFlags2 | 2) : (s32)(readFlags2 & ~2);
    nn::hid::AccelerometerReader* accelerometerReader = mAccelerometerReader;
    if (!accelerometerReader || !accelerometerReader->ReadLatest(&mAccelerometerStatus)) {
        mReadFlags &= ~4;
    } else {
        mReadFlags |= 4;
        mAccelerometerReader->ConvertToAcceleration(&mAcceleration, 1, &mAccelerometerStatus);
    }
    nn::hid::GyroscopeReader* gyroscopeReader = mGyroscopeReader;
    if (gyroscopeReader && gyroscopeReader->ReadLatest(&mGyroscopeStatus)) {
        newFlags = mReadFlags | 8;
    } else {
        newFlags = mReadFlags & ~8;
    }
    mReadFlags = newFlags;
}

sead::CtrDevice::CtrDevice(sead::ControllerMgr* mgr)
{
    u8* p;
    u8* p2;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mMgr = mgr;
    mPadReader = NULL;
    mTouchPanelReader = NULL;
    mAccelerometerReader = NULL;
    mGyroscopeReader = NULL;
    mReadFlags = 0;
    mId = 2;
    nn::hid::Initialize();
    if (!mPadReaderBuffer) {
        p = NULL;
    } else {
        p = &mPadReaderBuffer[0];
        new (p) nn::hid::PadReader(nn::hid::GetPad());
    }
    mPadReader = (nn::hid::PadReader*)p;
    if (mTouchPanelReaderBuffer) {
        nn::hid::TouchPanel* touchPanel = nn::hid::GetTouchPanel();
        field<s32>(this, 0x54) = -1;
        field<s32>(this, 0x58) = -1;
        field<s32>(this, 0x4C) = (s32)touchPanel;
        field<s32>(this, 0x50) = -1;
    }
    mTouchPanelReader = (nn::hid::TouchPanelReader*)mTouchPanelReaderBuffer;
    if (!mAccelerometerReaderBuffer) {
        p2 = NULL;
    } else {
        new ((void*)mAccelerometerReaderBuffer) nn::hid::AccelerometerReader(nn::hid::GetAccelerometer());
        p2 = &mAccelerometerReaderBuffer[0];
    }
    mAccelerometerReader = (nn::hid::AccelerometerReader*)p2;
}
