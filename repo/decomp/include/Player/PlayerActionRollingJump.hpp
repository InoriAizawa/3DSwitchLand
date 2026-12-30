#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerTailAttack;
class PlayerActionParts;
class PlayerCollisionSizeChanger;
class PlayerFigureStatus;
class PlayerRollingJumpParam;

// The jump out of a roll; a raccoon hits with the tail all the while.
// 0x20 bytes, as far as is known
class PlayerActionRollingJump : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionRollingJump, PlayerAction);
    PlayerActionRollingJump(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerTrigger* trigger, PlayerRollingJumpParam* param, PlayerFigureStatus* figureStatus, IUsePlayerTailAttack* tailAttack); // 0025208C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001B7A10 v0C
    virtual void move(); // 001B7C14 v10
    virtual void setup(); // 001B7A24 v14
    virtual void end(); // 001B7E7C v18

    PlayerActionParts* mParts; // 4
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 8
    PlayerRollingJumpParam* mParam; // C
    PlayerTrigger* mTrigger; // 10
    PlayerFigureStatus* mFigureStatus; // 14
    IUsePlayerTailAttack* mTailAttack; // 18
    bool mIsTailAttack; // 1C
    u8 unk1D[0x3];
};
