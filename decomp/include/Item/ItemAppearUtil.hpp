#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"

class WindowConfirm;
namespace al { class HitSensor; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

namespace rp { void appearItemKinokoSuperOrLeafPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0022571C
namespace rp { WindowConfirm* createWindowConfirm(const char* name, const char* messageLabel, const al::LayoutInitInfo& info); } // 00225814
namespace rp { bool isSensorPlayerFireBall(al::HitSensor* sensor); } // 0022593C
