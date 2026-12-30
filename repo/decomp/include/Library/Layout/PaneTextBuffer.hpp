#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class LayoutActor; }

namespace al { const char16* getPaneStringBuffer(al::LayoutActor* layout, const sead::SafeString& paneName); } // 00268DC0
namespace al { void startSeByAction(al::IUseAudioKeeper* user, const sead::SafeString& actionName); } // 00268DF0
