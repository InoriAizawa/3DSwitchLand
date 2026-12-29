#include "Player/PlayerActionConditionAnimEndTypes.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerActionConditionAnimEnd::isMet()
{
    s32 string[2];
    const char* animName = mAnimName;
    IUsePlayerAnimator* animator = mAnimator;
    if (!animName) {
        if (animator->isAnimEnd()) return true;
        if (mFrame >= 0) {
            IUsePlayerAnimator* animator2 = mAnimator;
            f32 animFrame3 = animator2->getAnimFrame();
            if (animFrame3 >= (f32)mFrame) return true;
        }
    } else {
        new (((sead::SafeString*)string)) sead::SafeString(animName);
        if (!animator->isAnim((*(sead::SafeString*)string))) return true;
        IUsePlayerAnimator* animator3 = mAnimator;
        if (animator3->isAnimEnd()) return true;
        if (mFrame >= 0) {
            IUsePlayerAnimator* animator4 = mAnimator;
            f32 animFrame9 = animator4->getAnimFrame();
            if (animFrame9 >= (f32)mFrame) return true;
        }
    }
    return false;
}

PlayerActionConditionAnimEnd::PlayerActionConditionAnimEnd(IUsePlayerAnimator* animator, const char* animName, s32 frame)
{
    mAnimator = animator;
    mFrame = frame;
    mAnimName = animName;
}
