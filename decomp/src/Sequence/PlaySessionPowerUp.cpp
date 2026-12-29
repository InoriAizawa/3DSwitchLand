#include "Sequence/PlaySessionPowerUp.hpp"

#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

// The white raccoon suit is kept as the normal one.
void rp::setPlaySessionFigure(s32 figure)
{
    PlaySession* playSession = getPlaySession();
    s32 powerUp = figure;
    if ((u32)powerUp > 6) powerUp = 6;
    playSession->mPowerUp = powerUp;
    if (powerUp == 6) playSession->mPowerUp = 3;
}

void rp::invalidateStageElapsedTime()
{
    getPlaySession()->mElapsedTime = -1;
}
