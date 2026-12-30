#include "Player/PlayerBoomerangAttack.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/IPlayerThrower.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerThrowAttack.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerBoomerangAttack::update()
{
    PlayerThrowAttack::update();
    if (!mIsThrowable) {
        IPlayerThrower* thrower = mThrower;
        if (vcall<s32>(thrower, 0x0) != 0) {
            PlayerEffect* effect = mEffect;
            effect->emit("BoomerangCatch");
        }
    }
    IPlayerThrower* thrower2 = mThrower;
    mIsThrowable = vcall<s32>(thrower2, 0x0);
}

PlayerBoomerangAttack::PlayerBoomerangAttack(PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker, PlayerEffect* effect)
    : PlayerThrowAttack(&sPlayerBoomerangAttackInfo, animator, input, thrower, figureStatus, standUpChecker)
{
    mIsThrowable = true;
    mEffect = effect;
}
