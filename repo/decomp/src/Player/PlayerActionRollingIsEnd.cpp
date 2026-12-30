#include "Player/PlayerActionRolling.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Types.hpp"

bool PlayerActionRolling::isEnd()
{
    if (mIsTailAttack) return (u32)mTailAttackFrame >= (u32)mTailAttackEndFrame ? 1 : 0;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    return animator->isAnimEnd();
}
