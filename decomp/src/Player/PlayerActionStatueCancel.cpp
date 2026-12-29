#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionStatue::isEnableCancel()
{
    s32 result;
    if (mState == 3) {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 statueCancelFrame = playerConst->getStatueCancelFrame();
        if (statueCancelFrame <= (u32)mStateFrame) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}
