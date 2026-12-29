#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class SwingMovement; }

// 0x1c bytes
class al::SwingMovement : public al::NerveExecutor
{
public:
    SwingMovement(const al::ActorInitInfo& info); // 00274210
    bool calcAngle(); // 001C7D78

    s32 mStep; // 8
    s32 mStartStepPercent; // C
    f32 mSwingAngle; // 10
    s32 mCycleStep; // 14
    f32 mAngle; // 18
};
