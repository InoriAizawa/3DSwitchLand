#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class Spotlight;
class WalkerStateWanderNrvWait;
class WalkerStateWanderNrvWalk;
namespace al { class NerveActionCtrl; }
namespace al { class NerveKeeper; }
namespace al { class NerveStateCtrl; }

// 0x18 bytes, as far as is known
class al::NerveKeeper
{
public:
    NerveKeeper(void* host, al::Nerve* nerve, s32 maxStates); // 00250608
    void setNerve(al::Nerve* nerve); // 001BEE5C
    Spotlight* update(); // 00250654
    s32 getCurrentNerve(); // 0032FD4C

    void* mHost; // 0
    al::Nerve* mNerve; // 4
    al::Nerve* mNextNerve; // 8
    s32 mStep; // C
    al::NerveStateCtrl* mStateCtrl; // 10
    al::NerveActionCtrl* mActionCtrl; // 14
};

// 0x4 bytes, as far as is known
class WalkerStateWanderNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C914 v00

};

extern WalkerStateWanderNrvWalk sWalkerStateWanderNrvWalk;
