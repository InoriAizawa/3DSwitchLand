#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVerticalAbsorber; }

// Holds back the camera's vertical movement while the player jumps.
// 0x28 bytes
class al::CameraVerticalAbsorber : public al::NerveExecutor
{
public:
    CameraVerticalAbsorber(); // 0025BD30
    void load(const al::ByamlIter& iter); // 0025BDA8
    void update(sead::Vector3f* lookAt, sead::Vector3f* position); // 0025BECC
    bool isNeedFollow(); // 002529B4
    void updateAbsorbHeight(const sead::Vector3f& lookAt); // 001A2788

    bool mIsInvalid; // 8
    u8 unk9[0x3];
    f32 mAbsorbHeight; // C
    u8 unk10; // 10
    u8 unk11[0x3];
    f32 mPlayerHeight; // 14
    sead::Vector3f mPrevLookAt; // 18
    s32 mPlayerAirFrame; // 24
};
