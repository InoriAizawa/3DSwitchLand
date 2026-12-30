#pragma once

#include "Library/Sound/C_003F3870.hpp"
#include "Library/Sound/SoundEmitter3DLine.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace al { class SoundSourceBox2f; }

// For a sound source that is a flat rectangle.
// 0x18 bytes, as far as is known
class al::SoundSourceBox2f : public C_003F3870
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundSourceBox2f, C_003F3870);
    u8 unk4[0x4];
    al::SoundRect mRect; // 8
};
