#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SoundVolumeControl; }
namespace al { class SoundVolumeControlHolder; }

// 0xc bytes, as far as is known
class al::SoundVolumeControlHolder
{
public:
    SoundVolumeControlHolder(s32 maxChildNum, const sead::SafeString& name, s32 num); // 00255708

    sead::PtrArray<al::SoundVolumeControl> mVolumeControls; // 0
};
