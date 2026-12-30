#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateDemoBattleStart;
class KoopaStateDemoBattleStartNrvEnd;
class KoopaStateDemoBattleStartNrvRoar;
class KoopaStateDemoBattleStartNrvStart;
class PlayerFigureStatus;
class PlayerPuppet;
class PlayerSound;
struct S_001428FC_64;
struct S_001980E0_;
struct S_002737DC_64;
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
struct S_001428FC_64
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001980E0_
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_002737DC_64
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Which model the player has now and which one comes next. The state of a change is 0 for none, 1 without a sound, 2 by damage, 3 with blinking.
// 0x18 bytes, as far as is known
class PlayerFigureStatus
{
public:
    PlayerFigureStatus(PlayerSound* sound); // 00198138
    void changeByItem(const s32& item); // 00225E14
    void update(); // 0026E13C
    bool isRaccoonDog(); // 0026EAA4
    void damage(); // 001980F4
    void changeSilently(const s32& figure); // 001980E0

    PlayerFigure mFigure; // 0
    PlayerFigure mNextFigure; // 4
    s32* unk8; // 8
    s32* unkC; // C
    u8 mChangeState; // 10
    u8 mAppliedChangeState; // 11
    u8 unk12[0x2];
    PlayerSound* mSound; // 14
};

// Bowser roars before the fight; the player can skip it once it has been seen.
// 0x14 bytes
class KoopaStateDemoBattleStart : public al::NerveStateBase
{
public:
    KoopaStateDemoBattleStart(Koopa* koopa); // 0019D6C4
    virtual void appear(); // 0019D698 v10

    Koopa* mKoopa; // C
    PlayerPuppet* mPuppet; // 10
};

namespace al { void requestCameraReset(); } // 002737F8
namespace rp { void changePlayerFigureToStart(); } // 0027380C
namespace rp { void changePlayerFigure(s32 figure); } // 0027381C
namespace rp { void endPuppet(PlayerPuppet** puppet); } // 00273840
namespace rp { void stopGhostPlayerRecord(al::LiveActor* actor); } // 002CCA78
namespace rp { void restartGhostPlayerRecord(al::LiveActor* actor); } // 002CCCB4
namespace rp { bool isPadTriggerAOrB(s32 port); } // 002CE730
namespace rp { bool isOnSessionFlag(const char* flagName); } // 0032AED4

extern KoopaStateDemoBattleStartNrvStart sKoopaStateDemoBattleStartNrvStart;
extern KoopaStateDemoBattleStartNrvRoar sKoopaStateDemoBattleStartNrvRoar;
extern KoopaStateDemoBattleStartNrvEnd sKoopaStateDemoBattleStartNrvEnd;
