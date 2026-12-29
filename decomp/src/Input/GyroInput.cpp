#include "Input/HidDevices.hpp"

#include "Input/GyroInput.hpp"
#include "Library/Nn/AccelerometerReader.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Gyroscope.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Library/Nn/GyroscopeStatus.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern const char* data_003A98E0;
extern u8 data_003EF684;
extern s32 sGyroscopeReaderNum;
extern u8 data_00424FD8[];

GyroInput::GyroInput()
{
    mReader = NULL;
    mZeroDriftMode = 1;
    mAngularVelocity = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mAngle.z = sead::Vector3f::zero.z;
    mAngle.x = x;
    mAngle.y = y;
    mSideDir = *&sead::Vector3f::ex;
    mUpDir = *&sead::Vector3f::ey;
    mFrontDir = *&sead::Vector3f::ez;
    mMagnification = 1.0f;
    mStickSpeed = 0.0f;
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
    nn::hid::Initialize();
    void* p = operator new(0x1500);
    void* p2 = p;
    if (p2) {
        new (p2) nn::hid::GyroscopeReader(NULL, nn::hid::GetGyroscope());
        p = p2;
    }
    mReader = (nn::hid::GyroscopeReader*)p;
    ((nn::hid::GyroscopeReader*)p)->Initialize();
    mReader->DisableAccRevise();
    mReader->EnableZeroPlay();
    mReader->SetZeroPlayParam(0.01f);
    mReader->SetZeroDriftMode(mZeroDriftMode);
    mReader->SetMagnification(mMagnification);
    mReader->EnableAxisRotation();
    mReader->SetAxisRotationMatrix(mBaseMtx);
}

GyroInput::~GyroInput()
{
    nn::hid::GyroscopeReader* reader = mReader;
    if (reader) {
        reader->~GyroscopeReader();
        operator delete(reader);
    }
}

s32 nn::hid::HidDevices::Initialize(const char* portName)
{
    s32 debugPadEvent;
    s32 gyroscopeEvent;
    s32 accelerometerEvent;
    s32 padEvent1;
    s32 padEvent0;
    s32 sharedMemory;
    sharedMemory = 0;
    padEvent0 = 0;
    padEvent1 = 0;
    accelerometerEvent = 0;
    gyroscopeEvent = 0;
    debugPadEvent = 0;
    if (data_003EF684 != 0) return (s32)(s32)0xE0A04FF9;
    s32 resultInit = nn::srv::initialize();
    if ((s32)(s32)0xFE400000 != resultInit << 0x16 && (s32)((u32)resultInit >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(resultInit, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 resultSession = nn::srv::GetServiceHandle((nn::Handle*)&sHidSession, portName, strlen(portName), 0);
    if ((s32)((u32)resultSession >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(resultSession, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 resultHandles = nn::hid::Ipc::GetIPCHandles(&sharedMemory, &padEvent0, &padEvent1, &accelerometerEvent, &gyroscopeEvent, &debugPadEvent);
    if ((s32)((u32)resultHandles >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(resultHandles, "", 0, "");
        nn::dbg::Break(0);
    }
    mSharedMemory.attachAndMap(sharedMemory, 0x2B0, true);
    s32 sharedMemoryAddr = mSharedMemory.mAddress;
    mPad = (nn::hid::PadLifoRing*)sharedMemoryAddr;
    mTouchPanel = (nn::hid::TouchPanelLifoRing*)(sharedMemoryAddr + 0xA8);
    mAccelerometer = (nn::hid::AccelerometerLifoRing*)(sharedMemoryAddr + 0x108);
    mGyroscope = (nn::hid::GyroscopeLowLifoRing*)(sharedMemoryAddr + 0x158);
    mDebugPad = (void*)(sharedMemoryAddr + 0x238);
    mPadEvent0 = padEvent0;
    mPadEvent1 = padEvent1;
    mAccelerometerEvent = accelerometerEvent;
    mGyroscopeEvent = gyroscopeEvent;
    mDebugPadEvent = debugPadEvent;
    data_003EF684 = 1;
    return 0;
}

nn::hid::HidDevices::~HidDevices()
{
    s32 v6;
    s32 v8;
    s32 v10;
    s32 v12;
    s32 v14;
    s32 v4;
    mSharedMemory.finalizeMapped();
    s32 handle = mSharedMemory.mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mSharedMemory.mHandle = 0;
    }
    s32 debugPadEvent = mDebugPadEvent;
    if (debugPadEvent != 0) {
        s32 v5 = ::svc<0x23, 0x1>(v6, debugPadEvent);
        mDebugPadEvent = 0;
    }
    s32 gyroscopeEvent = mGyroscopeEvent;
    if (gyroscopeEvent != 0) {
        s32 v7 = ::svc<0x23, 0x1>(v8, gyroscopeEvent);
        mGyroscopeEvent = 0;
    }
    s32 accelerometerEvent = mAccelerometerEvent;
    if (accelerometerEvent != 0) {
        s32 v9 = ::svc<0x23, 0x1>(v10, accelerometerEvent);
        mAccelerometerEvent = 0;
    }
    s32 padEvent1 = mPadEvent1;
    if (padEvent1 != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, padEvent1);
        mPadEvent1 = 0;
    }
    s32 padEvent0 = mPadEvent0;
    if (padEvent0 != 0) {
        s32 v13 = ::svc<0x23, 0x1>(v14, padEvent0);
        mPadEvent0 = 0;
    }
}

void nn::hid::Initialize()
{
    sHidDevices.Initialize(data_003A98E0);
}

s32 nn::hid::GetGyroscope()
{
    return (s32)&data_00424FE0;
}

// The chip needs 150 ms before the first reader gets anything.
nn::hid::GyroscopeReader::GyroscopeReader(nn::hid::AccelerometerReader* accelerometerReader, s32 gyroscope)
    : mAccelerometerReader(nn::hid::GetAccelerometer())
{
    s32 gyroscopeStatus[480];
    s32 b3b8[228];
    s32 v18;
    mIsFirstRead = true;
    mGyroscope = (nn::hid::Gyroscope*)gyroscope;
    mIndex = -1;
    mTick[0] = -1;
    mTick[1] = -1;
    nn::hid::Ipc::EnableGyroscopeLow();
    if (!accelerometerReader) mUsedAccelerometerReader = &mAccelerometerReader;
    if (accelerometerReader) mUsedAccelerometerReader = accelerometerReader;
    Initialize();
    field<s32>(b3b8, 0x38C) = 0;
    if (sGyroscopeReaderNum != 0) {
        if (mBufferedNum != 0) {
            field<s32>(b3b8, 0x388) = 0;
            constructArray(((nn::hid::GyroscopeStatus*)gyroscopeStatus), (void*)&construct<nn::hid::GyroscopeStatus>, 0x3C, 32);
            Read(((nn::hid::GyroscopeStatus*)gyroscopeStatus), (s32*)((s32)b3b8 + 0x388), 32);
            s32 readNum = field<s32>(b3b8, 0x388);
            if (readNum < 1) {
                memcpy(&mStatus, ((nn::hid::GyroscopeStatus*)gyroscopeStatus), readNum * 0xF << 2);
                s32 bufferedNum = mBufferedNum;
                s32 restNum = 1 - field<s32>(b3b8, 0x388);
                if (bufferedNum >= restNum) bufferedNum = restNum;
                mBufferedNum = bufferedNum;
                memcpy((u8*)this + field<s32>(b3b8, 0x388) * 60 + 0x7E0, (void*)mBuffer, bufferedNum * 0xF << 2);
                field<s32>(b3b8, 0x38C) = mBufferedNum + field<s32>(b3b8, 0x388);
            } else {
                memcpy(&mStatus, ((nn::hid::GyroscopeStatus*)gyroscopeStatus), 0x3C);
                field<s32>(b3b8, 0x38C) = 1;
            }
            mBufferedNum = 0;
        } else {
            Read(&mStatus, (s32*)((s32)b3b8 + 0x38C), 1);
        }
    } else {
        s32 v17 = ::svc<0x28, 0x0>(v18);
        s32 v19 = (s32)((s64)((u64)(u32)0xF4240 * (u32)0x96));
        s32 v20 = 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0x96)) >> 32);
        s32 v21 = (s32)(((s64)((u64)(u32)v19 * (u32)0x44A2FA85)) >> 32);
        s32 v22 = (s32)((s64)((u64)(u32)0 * (u32)v19));
        s32 v23 = (s32)((s64)((u64)(u32)v20 * (u32)0x44A2FA85));
        s32 v24 = v23 + v22 + v21;
        sGyroscopeReadyTickHigh = v18 + (v20 * 0 + ((v20 >> 0x1F) * 0x44A2FA85 + (s32)(((s64)((u64)(u32)v20 * (u32)0x44A2FA85)) >> 32)) + ((s16)0 * (s16)0 + (v19 * 0 + (s32)(((s64)((u64)(u32)0 * (u32)v19)) >> 32))) + ((u32)(v23 + v22) < (u32)v22) + (s32)((s64)v20 * 0) + ((u32)(v23 + v22) < (u32)0) + ((u32)(v23 + v22 + v21) < (u32)v21)) + ((u32)(v24 + v17) < (u32)v17);
        sGyroscopeReadyTickLow = v24 + v17;
    }
    sGyroscopeReaderNum++;
}

nn::hid::GyroscopeReader::~GyroscopeReader()
{
    nn::hid::Ipc::DisableGyroscopeLow();
    sGyroscopeReaderNum--;
}

nn::hid::GyroscopeStatus::GyroscopeStatus()
{

}

s32 nn::hid::GetAccelerometer()
{
    return (s32)data_00424FD8;
}

nn::hid::AccelerometerReader::~AccelerometerReader()
{
    nn::hid::Ipc::DisableAccelerometer();
}

s32 nn::hid::Ipc::GetIPCHandles(s32* sharedMemory, s32* padEvent0, s32* padEvent1, s32* accelerometerEvent, s32* gyroscopeEvent, s32* debugPadEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xA0000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) {
        *sharedMemory = field<s32>(tls(), 0x8C);
        *padEvent0 = field<s32>(tls(), 0x90);
        *padEvent1 = field<s32>(tls(), 0x94);
        *accelerometerEvent = field<s32>(tls(), 0x98);
        *gyroscopeEvent = field<s32>(tls(), 0x9C);
        *debugPadEvent = field<s32>(tls(), 0xA0);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::hid::Ipc::EnableGyroscopeLow()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x130000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::hid::Ipc::DisableGyroscopeLow()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x140000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::hid::Ipc::DisableAccelerometer()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x120000;
    s32 result = ::svc<0x32, 0x1>(v2, sHidSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
