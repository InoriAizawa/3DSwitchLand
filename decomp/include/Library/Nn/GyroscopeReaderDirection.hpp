#pragma once

#include "Library/Nn/AccelerometerReader.hpp"
#include "Library/Nn/GyroscopeStatus.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001F3C58_14C0;
struct S_001F407C;
namespace nn { namespace hid { class Direction; } }
namespace nn { namespace hid { class Gyroscope; } }
namespace nn { namespace hid { class GyroscopeLowLifoRing; } }
namespace nn { namespace hid { class GyroscopeReader; } }

// 0xc bytes, as far as is known
struct S_001F3C58_14C0
{
    u8 unk0[0x8];
    nn::hid::GyroscopeLowLifoRing* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001F407C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x1500 bytes, as far as is known
class nn::hid::GyroscopeReader
{
public:
    GyroscopeReader(nn::hid::AccelerometerReader* accelerometerReader, s32 gyroscope); // 001F4538
    ~GyroscopeReader(); // 001F4764
    bool ReadLatest(nn::hid::GyroscopeStatus* status); // 001F3AF4
    void Read(nn::hid::GyroscopeStatus* statuses, s32* readNum, s32 bufferNum); // 0023B8D0
    void SetDirection(const nn::hid::Direction& direction); // 001F3C0C
    void EnableZeroPlay(); // 001F3C34
    void DisableAccRevise(); // 001F3C40
    void SetZeroPlayParam(f32 radius); // 001F3C4C
    void SetZeroDriftMode(const u8& mode); // 0025F5B0
    void Initialize(); // 0025F628
    void SetMagnification(f32 magnification); // 0025F7B0
    void EnableAxisRotation(); // 001F48F0
    void SetAxisRotationMatrix(const sead::Matrix34f& mtx); // 001F499C
    void ResetAxisRotationMatrix(); // 001F3E50
    f32 UpdateDirection(); // 001F3C58
    f32 ReviseDirectionByAcceleration(nn::hid::Direction* direction, sead::Vector3f* acceleration); // 001F407C
    void UpdateAxisSpeed(f32* speed, s32* steadyNum, f32* zeroDrift, f32 scale, s32 rawSpeed, s32* history); // 0023B700
    void ReadCalibration(); // 001F3F30

    s32 mBufferedNum; // 0
    nn::hid::GyroscopeStatus mBuffer[32]; // 4
    bool mIsFirstRead; // 784
    u8 mZeroDriftMode; // 785
    u8 unk786[0x2];
    nn::hid::AccelerometerReader mAccelerometerReader; // 788
    nn::hid::GyroscopeStatus mStatus; // 7E0
    nn::hid::AccelerometerReader* mUsedAccelerometerReader; // 81C
    sead::Vector3f mPreviousSpeed; // 820
    sead::Vector3f mSpeedChange; // 82C
    sead::Vector3f mSpeedScale; // 838
    f32 mMagnification; // 844
    f32 mAngleStep; // 848
    f32 mDegreePerStep; // 84C
    f32 mRadianPerStep; // 850
    bool mIsEnableZeroPlay; // 854
    bool mIsEnableZeroDrift; // 855
    bool mIsEnableAccRevise; // 856
    bool mIsEnableAxisRotation; // 857
    f32 mZeroPlayRadius; // 858
    f32 mZeroDriftRadius; // 85C
    s32 mZeroDriftCount; // 860
    f32 mZeroDriftPower; // 864
    f32 mAccReviseWeight; // 868
    f32 mAccReviseRange; // 86C
    f32 mZeroPlayEffect; // 870
    f32 mZeroDriftEffect; // 874
    f32 mAccReviseEffect; // 878
    sead::Vector3f mZeroOffset; // 87C
    f64 mRawScale[3]; // 888
    f32 mZeroDrift[3]; // 8A0
    s32 mHistoryIndex; // 8AC
    s32 mHistoryX[256]; // 8B0
    s32 mHistoryY[256]; // CB0
    s32 mHistoryZ[256]; // 10B0
    f32 mAxisFactor[3]; // 14B0
    u8 unk14BC[0x4];
    nn::hid::Gyroscope* mGyroscope; // 14C0
    s32 mIndex; // 14C4
    s32 mTick[2]; // 14C8
    sead::Matrix34f mAxisRotationMtx; // 14D0
};

extern sead::Vector3f sZeroVector3;
extern nn::hid::Direction sIdentityDirection;
extern u8 data_00425034[];
