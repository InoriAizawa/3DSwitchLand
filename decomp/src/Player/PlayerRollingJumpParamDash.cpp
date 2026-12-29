#include "Player/PlayerRollingJumpParamDash.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerRollingJumpParamDash::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpDashGravityAccel();
}

f32 PlayerRollingJumpParamDash::getUpSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpDashUpSpeed();
}

const char* PlayerRollingJumpParamDash::getActionName()
{
    return "RollingAir";
}

f32 PlayerRollingJumpParamDash::getFrontSpeed(f32 speed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpDashFrontSpeed();
}
