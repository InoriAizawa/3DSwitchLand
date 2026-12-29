#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class Se; }

namespace al { al::Se* startSeByNameWithPitchAndVolume(al::IUseAudioKeeper* user, const sead::SafeString& soundName, f32 pitch, f32 volume); } // 00273FA8
