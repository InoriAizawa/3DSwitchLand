#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace rp { void turnKoopaFireDir(sead::Vector3f* dir, al::LiveActor* koopa, const sead::Vector3f& targetDir, f32 maxDegree); } // 00142460
