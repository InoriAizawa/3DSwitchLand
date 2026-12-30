#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AreaObj; }
namespace al { class LiveActor; }

namespace rp { void appearKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CCF9C
namespace al { bool calcWaterSurfacePos(sead::Vector3f* outPos, const sead::Vector3f& pos, al::AreaObj* waterArea, f32 checkHeight); } // 002CCFDC
