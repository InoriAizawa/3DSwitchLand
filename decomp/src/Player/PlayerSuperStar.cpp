#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerSuperStar.hpp"

PlayerSuperStar::PlayerSuperStar(PlayerAnimator* animator, PlayerEffect* effect, PlayerSound* sound, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerFigureStatus* figureStatus)
{
    mIsPlayingBgm = false;
    mIsActive = false;
    mIsEnding = false;
    mRestFrame = 0;
    mAnimator = animator;
    mEffect = effect;
    mSound = sound;
    mDamageInvalidTimer = damageInvalidTimer;
    mFigureStatus = figureStatus;
}

bool PlayerSuperStar::isActive()
{
    return mIsActive;
}
