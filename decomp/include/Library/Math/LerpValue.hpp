#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { f32 lerpValue(f32 rate, f32 start, f32 end); } // 002779BC
namespace al { void calcLocalOffsetTrans(sead::Vector3f* out, al::LiveActor* actor, const sead::Vector3f& offset); } // 00277A00
