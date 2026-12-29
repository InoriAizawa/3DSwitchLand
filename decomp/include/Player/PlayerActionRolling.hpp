#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerTailAttack;
class PlayerActionParts;
class PlayerActionRolling;
class PlayerCollisionSizeChanger;
class PlayerFigureStatus;
class PlayerInput;
class PlayerProperty;
class PlayerRollingParam;
class PlayerSplitVelocity;
class PlayerWearBox;
struct S_C_003CE914_10;
struct S_C_003CE914_20;
struct S_C_003CE914_20_0;
struct S_C_003CE914_24;
struct S_C_003CE914_24_0;
struct S_C_003CE914_2C;

// 0x8 bytes, as far as is known
struct S_C_003CE914_24_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003CE914_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CE914_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CE914_2C
{
    u8 unk0[0x4];
};

// The player's velocity taken apart: along the front, to the side and the rest, up and down.
// 0x34 bytes, as far as is known
class PlayerSplitVelocity
{
public:
    PlayerSplitVelocity(PlayerProperty* property); // 002D3380
    void addGravity(f32 accel); // 002D315C
    void setFallSpeed(f32 speed); // 002D319C
    void scaleSide(f32 rate); // 002D3204
    void scaleFront(f32 rate); // 002D3210
    void accelerateSide(PlayerInput* input, f32 accel, f32 brakeRate, f32 maxSpeed); // 002D321C
    void apply(); // 002D332C

    PlayerProperty* mProperty; // 0
    sead::Vector3f mSideDir; // 4
    sead::Vector3f mFrontVelocity; // 10
    sead::Vector3f mSideVelocity; // 1C
    sead::Vector3f mVerticalVelocity; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003CE914_24
{
    S_C_003CE914_24_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CE914_20
{
    S_C_003CE914_20_0* unk0; // 0
};

// Rolls on, and can be steered as long as the animation runs; a raccoon hits with the tail instead.
// 0x38 bytes, as far as is known
class PlayerActionRolling : public PlayerAction, public IUsePlayerActionEnd
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionRolling, PlayerAction);
    PlayerActionRolling(PlayerRollingParam* param, PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerTrigger* trigger, PlayerFigureStatus* figureStatus, IUsePlayerTailAttack* tailAttack, PlayerWearBox* wearBox); // 002520CC
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 0018EC14 v0C
    virtual void move(); // 0018EE18 v10
    virtual void setup(); // 0018EC28 v14
    virtual void end(); // 0018EFBC v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C

    PlayerActionParts* mParts; // 8
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // C
    u32 mFrame; // 10
    PlayerRollingParam* mParam; // 14
    PlayerTrigger* mTrigger; // 18
    PlayerFigureStatus* mFigureStatus; // 1C
    IUsePlayerTailAttack* mTailAttack; // 20
    PlayerWearBox* mWearBox; // 24
    bool mIsTailAttack; // 28
    u8 unk29[0x3];
    s32 mTailAttackFrame; // 2C
    s32 mTailAttackEndFrame; // 30
    s32 mSideAccelFrame; // 34
};

namespace rp { f32 applyStickDeadZone(f32 value); } // 001720D0
