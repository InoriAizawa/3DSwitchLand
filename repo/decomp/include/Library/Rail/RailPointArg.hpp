#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { s32 getRailPointArg0(al::LiveActor* actor, s32 pointNo); } // 0025AB34
namespace al { s32 getRailPointNo(al::LiveActor* actor); } // 0025AB78
namespace rp { void appearItemSuperStarPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0025ABE0
namespace al { s32 getRailPointArg1(al::LiveActor* actor, s32 pointNo); } // 0025AC20
namespace al { bool turnToRailDir(al::LiveActor* actor, f32 degree); } // 0025AC64
