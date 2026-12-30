#pragma once

#include "Player/PlayerActionBind_C.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerBind;
class PlayerActionBind;
class PlayerAttack;
class PlayerDamageInvalidTimer;
class PlayerWearBox;
struct S_00171A70_0;
struct S_00171A70__0;

// 0x20 bytes, as far as is known
struct S_00171A70_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x10 bytes, as far as is known
struct S_00171A70__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class IUsePlayerBind
{
public:
    virtual bool tryStartBind() = 0; // v00
    virtual void clearBindableSensors() = 0; // v04
    virtual void cancelBind() = 0; // v08
    virtual void sendMsg59() = 0; // v0C

};

// Something else moves the player: a pipe, a tree, a cannon; no propeller box can be put on meanwhile.
// 0x28 bytes, as far as is known
class PlayerActionBind : public PlayerAction, public IUsePlayerActionEnd, public PlayerActionBind_8, public PlayerActionBind_C
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBind, PlayerAction);
    PlayerActionBind(IUsePlayerBind* bindable, PlayerTrigger* trigger, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerAttack* attack, PlayerWearBox* wearBox); // 00171A70
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 001719C8 v0C
    virtual void move(); // 001719E4 v10
    virtual void setup(); // 001719CC v14
    virtual void end(); // 00171A44 v18
    virtual void onBindEnd(); // v1C
    virtual bool isEnableEnd() { return true; } // 00375EF8 for its second parent, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24

    bool mIsBindEnd; // 10
    u8 unk11[0x3];
    IUsePlayerBind* mBindable; // 14
    PlayerTrigger* mTrigger; // 18
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 1C
    PlayerAttack* mAttack; // 20
    PlayerWearBox* mWearBox; // 24
};
