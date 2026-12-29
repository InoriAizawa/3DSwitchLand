#pragma once

#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// For scenes without a player: the camera itself.
// 0x4 bytes, as far as is known
class SoundListenerTargetCamera : public al::SoundListenerTarget
{
public:
    virtual sead::Vector3f& getCameraPos(); // 0026CCC4 v00
    virtual sead::Matrix34f* getCameraViewMtx(); // 00272548 v04
    virtual f32 getCameraFovyDegree(); // 002684AC v08
    virtual sead::Vector3f& getTargetPos(); // 0034A668 v0C

};
