#include "Player/PlayerActionLand.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerModelHideRequest.hpp"

bool PlayerActionLand::isEnd()
{
    IUsePlayerAnimator* animator = mParts->mAnimator;
    return animator->isAnimEnd();
}
