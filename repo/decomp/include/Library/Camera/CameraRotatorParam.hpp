#pragma once

#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraRotatorParam; }

// How far the player can turn the camera, in degrees.
// 0x4 bytes, as far as is known
class al::CameraRotatorParam
{
public:
    CameraRotatorParam(); // 00187968
    void init(al::ByamlIter* info); // 00187914
    void invalidate(); // 00187904

    f32 mAngleMax; // 0
};
