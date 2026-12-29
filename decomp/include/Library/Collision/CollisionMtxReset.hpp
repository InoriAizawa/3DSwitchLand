#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { void resetAllCollisionMtx(al::LiveActor* actor); } // 001DE91C
namespace al { void rotateQuatZDirDegree(al::LiveActor* actor, const sead::Quatf& baseQuat, f32 degree); } // 001DE964
