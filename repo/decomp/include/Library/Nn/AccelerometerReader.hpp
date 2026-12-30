#pragma once

#include "Library/Sead/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nn { namespace hid { class AccelerometerReader; } }

// 0x58 bytes, as far as is known
class nn::hid::AccelerometerReader
{
public:
    AccelerometerReader(s32 accelerometer); // 001F4E64
    ~AccelerometerReader(); // 001F4EE8
    void DisableAxisRotation(); // 001F4910
    void SetAxisRotationMatrix(const sead::Matrix34f& mtx); // 001F49D8
    bool ReadLatest(nn::hid::AccelerometerStatus* status); // 001F482C
    void ConvertToAcceleration(sead::Vector3f* accelerations, s32 num, nn::hid::AccelerometerStatus* statuses); // 001F491C
    void ResetAxisRotationMatrix(); // 001F4A04
    void Read(nn::hid::AccelerometerStatus* statuses, s32* readNum, s32 bufferNum); // 001F4ACC
    void OffsetAndRotate(nn::hid::AccelerometerStatus* status); // 001F4CF0

    nn::hid::Accelerometer* mAccelerometer; // 0
    s16 mPlay; // 4
    s16 mSensitivity; // 6
    nn::hid::AccelerometerStatus mLatest; // 8
    nn::hid::AccelerometerStatus mOffset; // E
    u8 unk14[0x4];
    sead::Matrix34f mAxisRotationMtx; // 18
    bool mIsEnableOffset; // 48
    bool mIsEnableAxisRotation; // 49
    u8 unk4A[0x2];
    s32 mIndex; // 4C
    s32 mTick[2]; // 50
};
