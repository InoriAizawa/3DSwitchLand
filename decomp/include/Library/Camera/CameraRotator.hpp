#pragma once

#include "Types.hpp"

namespace al { class CameraRotator; }
namespace al { class CameraRotatorParam; }
namespace sead { class LookAtCamera; }

// Turns the camera to one side while the player asks for it.
// 0x10 bytes, as far as is known
class al::CameraRotator
{
public:
    CameraRotator(); // 00140558
    void reset(); // 00140364
    void resetDirection(); // 001403FC
    void update(sead::LookAtCamera* lookAtCamera, al::CameraRotatorParam* param); // 00140408
    void invalidate(); // 00140354
    void validate(); // 0014054C

    al::CameraRotatorParam* mParam; // 0
    s32 mDirection; // 4
    f32 mAngle; // 8
    bool mIsEnable; // C
    u8 unkD[0x3];
};
