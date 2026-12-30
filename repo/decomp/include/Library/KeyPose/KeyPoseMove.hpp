#pragma once

#include "Types.hpp"

namespace al { class KeyPoseKeeper; }

namespace al { f32 calcKeyMoveDistance(al::KeyPoseKeeper* keyPoseKeeper); } // 0027F434
namespace al { f32 calcKeyMoveSpeed(al::KeyPoseKeeper* keyPoseKeeper); } // 0027F480
namespace al { f32 calcKeyMoveMoveTime(al::KeyPoseKeeper* keyPoseKeeper); } // 0027F4CC
