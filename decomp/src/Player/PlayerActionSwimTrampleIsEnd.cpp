#include "Player/PlayerActionSwimTrample.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionSwimTrample::isEnableCancel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 swimTrampleCancelFrame3 = playerConst->getSwimTrampleCancelFrame();
    return swimTrampleCancelFrame3 < (f32)(u32)mFrame ? 1 : 0;
}
