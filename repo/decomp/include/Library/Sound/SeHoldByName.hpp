#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class LayoutActor; }
namespace al { class Se; }

namespace al { al::Se* holdSeByName(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 step); } // 0024E9F0
namespace al { void showLayout(al::LayoutActor* layout); } // 0024EAD0
