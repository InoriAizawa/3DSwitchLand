#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { f32 moveTransDampedWave(al::LiveActor* actor, const sead::Vector3f& baseTrans, const sead::Vector3f& dir, f32 rate, f32 waveHeight, f32 startHeight, f32 waveNum); } // 001DB08C
