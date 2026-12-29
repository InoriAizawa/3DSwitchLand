#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PunpunStageDamageLineNrvWait;

namespace al { f32 calcSquaredDistanceToSegment(const sead::Vector3f& pos, sead::Vector3f* segment, f32* rate); } // 002F27A4

extern PunpunStageDamageLineNrvWait sPunpunStageDamageLineNrvWait;
