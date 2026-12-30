#include "Player/PlayerJumpBroadParamLong.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerJumpBroadParamLong::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadLongGravityAccel();
}

f32 PlayerJumpBroadParamLong::getUpSpeed(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadLongUpSpeed();
}

f32 PlayerJumpBroadParamLong::getFrontSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getJumpBroadLongFrontSpeed();
}
