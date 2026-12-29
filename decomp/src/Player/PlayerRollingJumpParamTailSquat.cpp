#include "Player/PlayerRollingJumpParamTailSquat.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerRollingJumpParamTailSquat::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatGravityAccel();
}

f32 PlayerRollingJumpParamTailSquat::getUpSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatUpSpeed();
}

const char* PlayerRollingJumpParamTailSquat::getActionName()
{
    return "RollingAirShort";
}

f32 PlayerRollingJumpParamTailSquat::getFrontSpeed(f32 speed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatFrontSpeed();
}
