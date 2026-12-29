#include "Player/PlayerActionSwimHipDrop.hpp"
#include "Player/PlayerActionSwimHipDropState.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionSwimHipDrop::isEnableCancel()
{
    s32 result;
    if (mState == cPlayerActionSwimHipDropState_Land) {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 swimHipDropLandWaitFrame = playerConst->getSwimHipDropLandWaitFrame();
        if (swimHipDropLandWaitFrame <= mStateFrame) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}
