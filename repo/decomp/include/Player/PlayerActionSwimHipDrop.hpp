#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerActionSwimHipDropState.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerHipDropLand;
class PlayerActionParts;
class PlayerActionSwimHipDrop;
class PlayerVerticalLimitSkipFlag;
struct S_C_003CF1D0_1C;
struct S_C_003CF1D0_20;
struct S_C_003CF1D0_24;

// 0x4 bytes, as far as is known
struct S_C_003CF1D0_1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CF1D0_24
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CF1D0_20
{
    s32* unk0; // 0
};

// The ground pound under water.
// 0x28 bytes, as far as is known
class PlayerActionSwimHipDrop : public PlayerAction, public IUsePlayerActionEnd, public IUsePlayerActionCancel
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimHipDrop, PlayerAction);
    PlayerActionSwimHipDrop(PlayerActionParts* parts, PlayerVerticalLimitSkipFlag* activeFlag); // 001972E4
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 00196EDC v0C
    virtual void move(); // 00196F60 v10
    virtual void setup(); // 00196F24 v14
    virtual void end(); // 001972D4 v18
    virtual bool isEnableCancel(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    void updateDrop(); // 00197004
    void updateStart(); // 001971F8

    PlayerActionParts* mParts; // C
    PlayerVerticalLimitSkipFlag* mActiveFlag; // 10
    PlayerActionSwimHipDropState mState; // 14
    PlayerActionSwimHipDropState mNextState; // 18
    u32 mStateFrame; // 1C
    IUsePlayerHipDropLand* mHipDropListener; // 20
    u32 mGroundFrame; // 24
};
