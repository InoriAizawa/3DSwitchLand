#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }

namespace al { void stopSeByName(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 fadeFrames); } // 00273B14
