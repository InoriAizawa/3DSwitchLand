#include "Player/PlayerActionLand.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerActionLand::isEnableCancel()
{
    s32 actionName[2];
    s32 result;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("WallHitLand");
    if (animator->isAnim((*(sead::SafeString*)actionName))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        f32 animFrame_ = animator2->getAnimFrame();
        PlayerConst* playerConst = rp::getPlayerConst();
        if (!((f32)(u32)playerConst->getWallHitLandFrame() <= animFrame_)) {
            result = 0;
            return result;
        }
    }
    result = 1;
    return result;
}
