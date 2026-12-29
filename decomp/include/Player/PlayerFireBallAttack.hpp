#pragma once

#include "Player/PlayerThrowAttack.hpp"

class IPlayerThrower;
class PlayerAnimator;
class PlayerFigureStatus;
class PlayerInput;
class PlayerStandUpChecker;
class PlayerThrowAttackInfo;

// 0x30 bytes
class PlayerFireBallAttack : public PlayerThrowAttack
{
public:
    PlayerFireBallAttack(PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker); // 00162DDC

};

extern PlayerThrowAttackInfo sPlayerFireBallAttackInfo;
