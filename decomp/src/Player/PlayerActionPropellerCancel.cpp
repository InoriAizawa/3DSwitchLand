#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionPropeller::isEnableCancel()
{
    s32 result;
    PlayerInput* input = mParts->mInput;
    if (input->isHoldJump()) {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 riseFrame = playerConst->getPropellerRiseFrame();
        u32 propellerRiseEndFrame = playerConst->getPropellerRiseEndFrame();
        if (propellerRiseEndFrame + riseFrame > mRiseFrame) {
            result = 0;
            return result;
        }
    }
    result = 1;
    return result;
}
