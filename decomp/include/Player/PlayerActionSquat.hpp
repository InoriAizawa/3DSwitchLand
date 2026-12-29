#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionSquat_4.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSquat;
class PlayerCollision;
class PlayerCollisionSizeChanger;
class PlayerProperty;
class PlayerSquatState;
class PlayerStandUpChecker;
struct S_C_003CFC64_20;

// 0x4 bytes, as far as is known
struct S_C_003CFC64_20
{
    u8 unk0[0x4];
};

// 0 is the start, 1 waiting, 2 waiting with full charge, 3 walking, 4 turning around.
// 0x8 bytes, as far as is known
class PlayerSquatState
{
public:
    s32 mState; // 0
    bool mIsChanged; // 4
    u8 unk5[0x3];
};

// Squatting: waiting, walking and turning around, and charging the backward somersault while the button is held.
// 0x34 bytes, as far as is known
class PlayerActionSquat : public PlayerAction, public PlayerActionSquat_4
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSquat, PlayerAction);
    PlayerActionSquat(PlayerActionParts* parts, PlayerStandUpChecker* standUpChecker, PlayerCollisionSizeChanger* collisionSizeChanger); // 0019E5CC
    virtual f32 getJumpCharge(); // v08
    virtual void moveCollision(); // 00252F38 v0C
    virtual void move(); // 0019E4C0 v10
    virtual void setup(); // 0019E398 v14
    virtual void end(); // 0019E578 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    void updateTurn(); // 0019DDA4
    void updateState(); // 0019DF54
    void updateChargeEffect(); // 0019E2B0
    bool tryStartTurn(); // 00252FAC
    void updateCharge(); // 0025312C
    void updateMove(); // 002531A0

    PlayerActionParts* mParts; // 8
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // C
    PlayerStandUpChecker* mStandUpChecker; // 10
    f32 mJumpCharge; // 14
    PlayerSquatState* mState; // 18
    bool mIsCharged; // 1C
    u8 unk1D[0x3];
    u32 mTurnFrame; // 20
    sead::Vector3f mTurnDir; // 24
    f32 mTurnAngle; // 30
};

namespace rp { void movePlayerCollision(PlayerCollision* collision, PlayerProperty* property); } // 00252F48
