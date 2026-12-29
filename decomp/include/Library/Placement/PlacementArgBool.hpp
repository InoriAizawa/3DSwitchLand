#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class IUseAudioKeeper; }
namespace al { class Se; }

namespace al { bool tryGetArg1(bool* arg, const al::ActorInitInfo& info); } // 00270F38
namespace al { al::Se* startSeByNameWithVolume(al::IUseAudioKeeper* user, const sead::SafeString& soundName, f32 volume); } // 00270F4C
