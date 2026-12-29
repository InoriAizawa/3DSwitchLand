#pragma once

#include "Library/Sound/C_003F3870.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace al { class SoundSourceRadius; }

// For a sound source that is a sphere or a ring.
// 0xc bytes, as far as is known
class al::SoundSourceRadius : public C_003F3870
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundSourceRadius, C_003F3870);
    u8 unk4[0x4];
    f32 mRadius; // 8
};
