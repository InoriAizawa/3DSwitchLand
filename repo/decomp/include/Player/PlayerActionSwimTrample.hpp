#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSwimTrample;
struct S_C_003D0814_10;

// 0x4 bytes, as far as is known
struct S_C_003D0814_10
{
    u8 unk0[0x4];
};

// The small hop after jumping on something under water.
// 0x14 bytes, as far as is known
class PlayerActionSwimTrample : public PlayerAction, public IUsePlayerActionCancel, public IUsePlayerActionEnd
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimTrample, PlayerAction);
    PlayerActionSwimTrample(PlayerActionParts* parts); // 001A7254
    virtual bool isEnableCancel(); // v08
    virtual void moveCollision(); // 001A7150 v0C
    virtual void move(); // 001A71EC v10
    virtual void setup(); // 001A7164 v14
    virtual void end() {} // 0013DE44, v18
    virtual bool isEnd(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20

    PlayerActionParts* mParts; // C
    s32 mFrame; // 10
};
