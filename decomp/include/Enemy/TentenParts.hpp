#pragma once

#include "Math/Vector.hpp"

class TentenNrvBlowDown;
class TentenNrvHipDropDown;
class TentenNrvPressDown;
namespace al { class LiveActor; }

namespace rp { void appearOneUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CCEA4

extern TentenNrvPressDown sTentenNrvPressDown;
extern TentenNrvHipDropDown sTentenNrvHipDropDown;
extern TentenNrvBlowDown sTentenNrvBlowDown;
