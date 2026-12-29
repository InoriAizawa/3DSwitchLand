#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class FixPosCamera; }

// Stands still and turns to the player.
// 0x5c bytes
class al::FixPosCamera : public al::Camera
{
public:
    FixPosCamera(const char* name); // 00179E8C
    virtual void load(al::ByamlIter* iter); // 00179E40 v00
    virtual void calc(); // 00179DB8 v18

    sead::Vector3f mCameraPos; // 4C
    f32 mUpOffset; // 58
};
