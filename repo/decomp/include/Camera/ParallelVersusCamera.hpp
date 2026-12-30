#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }
namespace al { class CameraVerticalAbsorber; }

// Keeps its direction and moves back until the player and the opponent both fit into the picture.
// 0x78 bytes
class ParallelVersusCamera : public al::Camera
{
public:
    ParallelVersusCamera(const char* name); // 001B6DD4
    virtual void load(al::ByamlIter* iter); // 001B6CBC v00
    virtual void setTargetPos(sead::Vector3f* targetPos); // 001B6908 v08
    virtual void calc(); // 001B6910 v18

    al::CameraVerticalAbsorber* mVerticalAbsorber; // 4C
    f32 mDistanceMin; // 50
    f32 mDistanceMax; // 54
    f32 mFovyVersus; // 58
    f32 mAngleV; // 5C
    f32 mAngleH; // 60
    f32 mUpOffset; // 64
    f32 mSideOffset; // 68
    f32 mSideDegree; // 6C
    f32 mPushDistance; // 70
    sead::Vector3f* mTargetPos; // 74
};
