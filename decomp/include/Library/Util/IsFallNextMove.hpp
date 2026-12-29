#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { bool isFallNextMove(al::LiveActor* actor, f32 frontDistance, f32 upDistance, f32 downDistance); } // 00190ADC
namespace al { bool isFallNextMove(const sead::Vector3f& trans, const sead::Vector3f& velocity, const sead::Vector3f& gravity, f32 frontDistance, f32 upDistance, f32 downDistance); } // 00190B2C
