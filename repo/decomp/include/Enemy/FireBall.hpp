#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace NrvFireBall { class FireBallNrvShot; }

namespace al { s32 getMaxAbsElementIndex(const sead::Vector3f& vec); } // 001E11AC
namespace al { void makeMtxFrontNoSupport(sead::Matrix34f* mtx, const sead::Vector3f& front); } // 001E15FC
namespace al { sead::Quatf* makeQuatFrontNoSupport(sead::Quatf* quat, const sead::Vector3f& front); } // 001E2890

extern NrvFireBall::FireBallNrvShot sFireBallNrvShot;
