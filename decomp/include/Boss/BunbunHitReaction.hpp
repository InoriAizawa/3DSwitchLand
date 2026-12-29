#pragma once

#include "Math/Vector.hpp"

namespace al { class LiveActor; }

namespace rp { void startWallHitReaction(al::LiveActor* actor, sead::Matrix34f* wallMtx, sead::Matrix34f* sideWallMtx); } // 00148A8C
