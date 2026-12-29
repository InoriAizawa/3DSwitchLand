#include "Player/PlayerActionConditionHipDropLandJump.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerActionConditionHipDropLandJump::isMet()
{
    s32 actionName[2];
    s32 isJump;
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("HipDropLand");
    if (animator->isAnim((*(sead::SafeString*)actionName))) {
        IUsePlayerAnimator* animator2 = mAnimator;
        if (animator2->getAnimFrame() >= 1.0f) {
            PlayerCollision* collision = mCollision;
            if (collision->isOnGround()) {
                PlayerInput* input = mInput;
                if (input->isJumpTriggeredRecently()) {
                    isJump = 1;
                    return isJump;
                }
            }
        }
    }
    isJump = 0;
    return isJump;
}

PlayerActionConditionHipDropLandJump::PlayerActionConditionHipDropLandJump(IUsePlayerAnimator* animator, PlayerCollision* collision, PlayerInput* input)
{
    mAnimator = animator;
    mCollision = collision;
    mInput = input;
}
