#pragma once

#include "Library/Sound/SoundPosition.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3D; }

// 0x4 bytes, as far as is known
class al::SoundPosition3D : public al::SoundPosition
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition3D, al::SoundPosition);
    SoundPosition3D(); // 001D7904
    virtual sead::Vector3f* getTransPtr() = 0; // v10
    virtual sead::Vector3f* getTrans(); // 00334650 v14

};
