#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionStatue::isEnd()
{
    bool isFallOff;
    if (mState == 3) {
        PlayerConst* playerConst = rp::getPlayerConst();
        u32 statueFrameMax = playerConst->getStatueFrameMax();
        if (statueFrameMax <= (u32)mStateFrame) goto LF;
    }
    isFallOff = mIsFallOff;
    if (!isFallOff) return isFallOff;
LF:;
    isFallOff = true;
    return isFallOff;
}
