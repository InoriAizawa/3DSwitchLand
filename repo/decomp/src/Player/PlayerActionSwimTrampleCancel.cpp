#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimTrample.hpp"
#include "Player/PlayerModelHideRequest.hpp"

bool PlayerActionSwimTrample::isEnd()
{
    IUsePlayerAnimator* animator = mParts->mAnimator;
    return animator->isAnimEnd();
}
