#pragma once

#include "Library/Sound/C_003F3870.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace al { class SoundSourceVector3f; }

// For a sound source that is a line: from its own place to there.
// 0x14 bytes, as far as is known
class al::SoundSourceVector3f : public C_003F3870
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundSourceVector3f, C_003F3870);
    u8 unk4[0x4];
    sead::Vector3f mVector; // 8
};
