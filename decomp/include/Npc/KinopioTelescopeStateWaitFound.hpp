#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class KinopioTelescope;
class KinopioTelescopeStateWaitFoundNrvWait;

// Ends when the Toad has been large enough on the screen for a quarter of a second.
// 0x14 bytes
class KinopioTelescopeStateWaitFound : public al::NerveStateBase
{
public:
    KinopioTelescopeStateWaitFound(KinopioTelescope* kinopio, f32 judgeRadius); // 00190A88
    virtual void appear(); // 00190A74 v10
    bool isFound(); // 0032C7F0

    KinopioTelescope* mKinopio; // C
    f32 mJudgeRadius; // 10
};

extern KinopioTelescopeStateWaitFoundNrvWait sKinopioTelescopeStateWaitFoundNrvWait;
