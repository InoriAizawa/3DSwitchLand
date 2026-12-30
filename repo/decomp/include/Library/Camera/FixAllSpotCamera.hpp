#pragma once

#include "Library/Camera/Camera.hpp"
#include "Raw.hpp"

namespace al { class ByamlIter; }
namespace al { class FixAllSpotCamera; }

// Stays exactly as the camera before it was when it took over.
// 0x4c bytes
class al::FixAllSpotCamera : public al::Camera
{
public:
    FixAllSpotCamera(const char* name); // 0019A750
    virtual void load(al::ByamlIter* iter); // 00253580 v00
    virtual void v3(); // 0019A6E0 v0C

};
