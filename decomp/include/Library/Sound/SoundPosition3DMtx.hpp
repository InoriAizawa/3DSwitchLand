#pragma once

#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DMtx; }

// 0x4 bytes, as far as is known
class al::SoundPosition3DMtx : public al::SoundPosition3D
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition3DMtx, al::SoundPosition3D);
    SoundPosition3DMtx(); // 001E3E50
    virtual sead::Matrix34f* getMtxPtr() = 0; // v18
    virtual sead::Matrix34f* getMtx(); // 00336254 v1C

};
