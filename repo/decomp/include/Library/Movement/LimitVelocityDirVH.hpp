#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class FunctorBase; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

namespace al { void limitVelocityDirVH(al::LiveActor* actor, const sead::Vector3f& dir, f32 limitV, f32 limitH); } // 001E13C8
namespace al { bool listenStageSwitchOffA(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOff); } // 001E1548
