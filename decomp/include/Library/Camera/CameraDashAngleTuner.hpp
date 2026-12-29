#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

namespace al { class CameraDashAngleTuner; }
namespace al { class CameraDashAngleTunerParam; }
namespace sead { class LookAtCamera; }

// Tilts and moves the camera back while the player dashes.
// 0x14 bytes
class al::CameraDashAngleTuner : public al::NerveExecutor
{
public:
    CameraDashAngleTuner(); // 00193F54
    void reset(); // 00193CBC
    void update(sead::LookAtCamera* lookAtCamera, al::CameraDashAngleTunerParam* param); // 00193CD8

    f32 mAddAngle; // 8
    f32 mZoomOutOffset; // C
    bool mIsEnable; // 10
    u8 unk11[0x3];
};
