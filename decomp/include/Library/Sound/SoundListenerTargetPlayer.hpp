#pragma once

#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// For scenes with a player.
// 0x4 bytes, as far as is known
class SoundListenerTargetPlayer : public al::SoundListenerTarget
{
public:
    virtual sead::Vector3f& getCameraPos(); // 0034E0D0 v00
    virtual sead::Matrix34f* getCameraViewMtx(); // 0034E0DC v04
    virtual f32 getCameraFovyDegree(); // 0034E0D8 v08
    virtual sead::Vector3f& getTargetPos(); // 0034E0D4 v0C

};
