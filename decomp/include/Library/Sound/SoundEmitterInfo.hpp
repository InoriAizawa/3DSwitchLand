#pragma once

#include "Math/Vector.hpp"

namespace al { class SoundEmitterInfo; }
namespace al { class SoundSource; }

// 0x1c bytes
class al::SoundEmitterInfo
{
public:
    virtual void vf00() {}
    SoundEmitterInfo(); // 001D9D3C
    void clear(); // 001D9D14

    const char* mName; // 4
    const char* mJointName; // 8
    sead::Vector3f mOffset; // C
    al::SoundSource* mSoundSource; // 18
};
