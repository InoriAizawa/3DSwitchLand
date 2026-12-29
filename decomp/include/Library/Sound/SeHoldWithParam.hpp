#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseAudioKeeper; }
namespace al { class LiveActor; }

namespace al { void tryHoldSeWithParam(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 param); } // 00262808
namespace al { f32 isSameSign(f32 a, f32 b); } // 00262854
namespace al { bool isCollidedGroundEdge(al::LiveActor* actor); } // 0026287C
