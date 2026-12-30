#pragma once

#include "Types.hpp"

class PlayerDecoration;
class PlayerModel;
class PlayerTailSklAnimCtrl;
struct S_0033083C_28;
struct S_0033083C_28_0;
namespace al { class AnimPlayerSkl; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_0033083C_28
{
    S_0033083C_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_0033083C_28_0
{
    u8 unk0[0x20];
    al::AnimPlayerSkl* unk20; // 20
};

// Plays the tail's own animation for what the player does, in step with it; while running the one of the run.
// 0x14 bytes
class PlayerTailSklAnimCtrl
{
public:
    PlayerTailSklAnimCtrl(PlayerDecoration* tail, PlayerModel* playerModel, const char* waitActionName); // 001B9248
    virtual void init(); // 00190314 v00
    virtual void update(); // 001B9148 v04
    void updateByPlayerAnim(); // 00190220

    PlayerDecoration* mTail; // 4
    PlayerModel* mPlayerModel; // 8
    const char* mWaitActionName; // C
    const char* mPlayingActionName; // 10
};

namespace al { f32 getSklAnimBlendWeight(al::LiveActor* actor, s32 index); } // 0033083C
