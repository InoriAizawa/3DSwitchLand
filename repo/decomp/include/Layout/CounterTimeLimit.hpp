#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Types.hpp"

class CounterTimeLimit;
struct S_00184FC8;
namespace al { class LayoutInitInfo; }

// 0x4 bytes, as far as is known
struct S_00184FC8
{
    s32 unk0; // 0
};

// The stage's timer; the music gets faster and the digits red for the last 100.
// 0x40 bytes, as far as is known
class CounterTimeLimit : public al::LayoutActor, public al::ISceneObj
{
public:
    CounterTimeLimit(al::LayoutInitInfo* info); // 00176DE8
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    void updateTimeText(); // 00258834
    void stop(); // 00276E98
    void restart(); // 00276D3C
    void startPause(); // 00176D2C
    void endPause(); // 00176D78
    bool isTimeUp(); // 0032AF24

    s32 mTimeStep; // 34
    s32 mTimeUpWaitStep; // 38
    bool mIsStoppedBeforePause; // 3C
    u8 unk3D[0x3];
};

namespace rp { void tryGetStageTimer(s32* time); } // 00184FC8
namespace al { void startHurryUpBgm(); } // 001D57F8
namespace al { void setHurryUpBgmTempo(); } // 001D5964
