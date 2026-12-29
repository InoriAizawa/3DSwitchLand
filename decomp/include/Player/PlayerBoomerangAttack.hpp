#pragma once

#include "Player/PlayerThrowAttack.hpp"
#include "Types.hpp"

class IPlayerThrower;
class PlayerAnimator;
class PlayerEffect;
class PlayerFigureStatus;
class PlayerInput;
class PlayerStandUpChecker;
class PlayerThrowAttackInfo;

// 0x38 bytes
class PlayerBoomerangAttack : public PlayerThrowAttack
{
public:
    PlayerBoomerangAttack(PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker, PlayerEffect* effect); // 001989D8
    virtual void update(); // 0019896C v00

    PlayerEffect* mEffect; // 30
    bool mIsThrowable; // 34
    u8 unk35[0x3];
};

extern PlayerThrowAttackInfo sPlayerBoomerangAttackInfo;
