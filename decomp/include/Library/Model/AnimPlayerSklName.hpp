#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class Se; }

namespace al { al::Se* holdSeByNameWithPitchAndVolume(al::IUseAudioKeeper* user, const sead::SafeString& name, f32 pitch, f32 volume); } // 002625A8
namespace al { f32 normalize(f32 value, f32 min, f32 max); } // 00262600
namespace al { bool isInitializedMiiSystem(); } // 00262670
