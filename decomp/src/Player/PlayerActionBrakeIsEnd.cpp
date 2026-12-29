#include "Player/PlayerActionBrake.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionBrake::isEnd()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 brakeStopFrame = playerConst->getBrakeStopFrame();
    return brakeStopFrame == mFrame ? 1 : 0;
}
