#pragma once

#include "Library/Camera/Camera.hpp"
#include "Raw.hpp"

namespace al { class ByamlIter; }
namespace al { class ProgramableCamera; }

// Does nothing by itself: whoever starts it sets the position and the point it looks at.
// 0x4c bytes
class al::ProgramableCamera : public al::Camera
{
public:
    ProgramableCamera(const char* name); // 001A2494
    virtual void load(al::ByamlIter* iter); // 001A2490 v00

};
