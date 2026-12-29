#pragma once

#include "Library/Camera/Camera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class FixPosSpotCamera; }

// Stays where the camera before it was and only turns to the player.
// 0x50 bytes
class al::FixPosSpotCamera : public al::Camera
{
public:
    FixPosSpotCamera(const char* name); // 0019A8E4
    virtual void load(al::ByamlIter* iter); // 0019A8AC v00
    virtual void v3(); // 0019A790 v0C
    virtual void calc(); // 0019A7E0 v18

    f32 mUpOffset; // 4C
};
