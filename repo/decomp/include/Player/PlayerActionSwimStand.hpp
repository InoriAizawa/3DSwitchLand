#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSwimStand;
class PlayerAttack;
class PlayerBodyTilt;
class PlayerVerticalLimitSkipFlag;
class PlayerWaterFlow;
struct S_C_003CFC98_2C;
struct S_C_003CFC98_2C_0;

// 0x8 bytes, as far as is known
struct S_C_003CFC98_2C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003CFC98_2C
{
    S_C_003CFC98_2C_0* unk0; // 0
};

// Swimming upright: treading water, a stroke upward for each push of the jump button, walking on the ground.
// 0x34 bytes, as far as is known
class PlayerActionSwimStand : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimStand, PlayerAction);
    PlayerActionSwimStand(PlayerActionParts* parts, PlayerAttack* attack, PlayerTrigger* trigger, PlayerWaterFlow* waterFlow, PlayerBodyTilt* bodyTilt, PlayerVerticalLimitSkipFlag* upperPunchFlag); // 0019EFAC
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 0019EDB0 v0C
    virtual void move(); // 0019EEA8 v10
    virtual void setup(); // 0019EDC0 v14
    virtual void end(); // 0019EF70 v18
    void updateAnim(); // 0019E638
    void updateVelocity(); // 0019EBA4

    PlayerActionParts* mParts; // 4
    PlayerAttack* mAttack; // 8
    PlayerTrigger* mTrigger; // C
    PlayerWaterFlow* mWaterFlow; // 10
    PlayerBodyTilt* mBodyTilt; // 14
    s32 mStrokeFrame; // 18
    f32 unk1C; // 1C
    bool mIsOnGround; // 20
    u8 unk21[0x3];
    s32 mMoveAnimFrame; // 24
    const char* mStartAnimName; // 28
    PlayerVerticalLimitSkipFlag* mUpperPunchFlag; // 2C
    s32 mUpperPunchFrame; // 30
};
