#include "Player/PlayerActionHipDrop.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerActionHipDrop::isEnableCancel()
{
    s32 actionName[2];
    s32 result;
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("HipDropLand");
    if (animator->isAnim((*(sead::SafeString*)actionName))) {
        IUsePlayerAnimator* animator2 = mAnimator;
        f32 animFrame_ = animator2->getAnimFrame();
        PlayerConst* playerConst = rp::getPlayerConst();
        if ((f32)(u32)playerConst->getHipDropLandWaitFrame() <= animFrame_) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}
