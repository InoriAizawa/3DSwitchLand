#include "Player/PlayerJumpBroadParamShort.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerJumpBroadParamShort::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadShortGravityAccel();
}

f32 PlayerJumpBroadParamShort::getUpSpeed(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadShortUpSpeed();
}

f32 PlayerJumpBroadParamShort::getFrontSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadShortFrontSpeed();
}
