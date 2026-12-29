#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class IUseNerve; }

namespace al { bool isGreaterStep(al::IUseNerve* user, s32 step); } // 002799E4
namespace al { void rotateQuatRadian(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& axis, f32 radian); } // 00279A0C
