#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerActionHipDropState.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class IUsePlayerHipDropLand;
class PlayerActionHipDrop;
class PlayerCollision;
class PlayerInput;
class PlayerProperty;
class PlayerVerticalLimitSkipFlag;
struct S_C_003CE8D0_1C;
struct S_C_003CE8D0_2C;

// 0x4 bytes, as far as is known
struct S_C_003CE8D0_2C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CE8D0_1C
{
    s32* unk0; // 0
};

// The ground pound: a turn in the air, the drop and the landing.
// 0x30 bytes, as far as is known
class PlayerActionHipDrop : public PlayerAction, public IUsePlayerActionEnd, public IUsePlayerActionCancel
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionHipDrop, PlayerAction);
    PlayerActionHipDrop(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerCollision* collision, PlayerVerticalLimitSkipFlag* verticalLimitSkipFlag, PlayerInput* input); // 0018EB9C
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 0018E918 v0C
    virtual void move(); // 0018E9C8 v10
    virtual void setup(); // 0018E9A0 v14
    virtual void end(); // 0018EB8C v18
    virtual bool isEnableCancel(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    void startDrop(); // 0018E87C

    IUsePlayerAnimator* mAnimator; // C
    PlayerProperty* mProperty; // 10
    PlayerCollision* mCollision; // 14
    bool mIsEnd; // 18
    u8 unk19[0x3];
    IUsePlayerHipDropLand* mHipDropListener; // 1C
    PlayerVerticalLimitSkipFlag* mVerticalLimitSkipFlag; // 20
    PlayerInput* mInput; // 24
    PlayerActionHipDropState mState; // 28
    u32 mStateFrame; // 2C
};
