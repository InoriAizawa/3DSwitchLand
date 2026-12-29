#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

namespace al { class ByamlIter; }
namespace al { class FixAllCamera; }

// Stands still and looks at a point that stays the same, too.
// 0x64 bytes
class al::FixAllCamera : public al::Camera
{
public:
    FixAllCamera(const char* name); // 00179D68
    virtual void load(al::ByamlIter* iter); // 00179D1C v00
    virtual void calc(); // 00260C0C v18

    sead::Vector3f mCameraPos; // 4C
    sead::Vector3f mLookAtPos; // 58
};
