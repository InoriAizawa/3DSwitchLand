#include "Player/PlayerFireBallAttack.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/IPlayerThrower.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerThrowAttack.hpp"

PlayerFireBallAttack::PlayerFireBallAttack(PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker)
    : PlayerThrowAttack(&sPlayerFireBallAttackInfo, animator, input, thrower, figureStatus, standUpChecker)
{

}
