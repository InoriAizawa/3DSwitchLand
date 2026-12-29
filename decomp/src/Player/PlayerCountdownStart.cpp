#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"

void PlayerCountdown::start()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    mFrame = playerConst->getSwimSquatEndFrame();
}
