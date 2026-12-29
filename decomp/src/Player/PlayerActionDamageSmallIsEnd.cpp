#include "Player/PlayerActionDamageSmall.hpp"
#include "Player/PlayerModelHideRequest.hpp"

bool PlayerActionDamageSmall::isEnd()
{
    IUsePlayerAnimator* animator = mAnimator;
    return animator->isAnimEnd();
}
