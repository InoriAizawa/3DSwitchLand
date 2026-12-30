#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }

namespace al { bool turnQuatToDirectionH(sead::Quatf* quat, const sead::Vector3f& dir, f32 degree); } // 00240E28
namespace al { s32 getSaveDataLastResult(); } // 00240F74
namespace al { bool tryGetScale(sead::Vector3f* scale, const al::ByamlIter& iter); } // 00240FA0
