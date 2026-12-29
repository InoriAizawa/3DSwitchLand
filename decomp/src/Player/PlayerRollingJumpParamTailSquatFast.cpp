#include "Player/PlayerRollingJumpParamTailSquatFast.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerRollingJumpParamTailSquatFast::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatFastGravityAccel();
}

f32 PlayerRollingJumpParamTailSquatFast::getUpSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatFastUpSpeed();
}

const char* PlayerRollingJumpParamTailSquatFast::getActionName()
{
    return "RollingAirShort";
}

f32 PlayerRollingJumpParamTailSquatFast::getFrontSpeed(f32 speed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpTailSquatFastFrontSpeed();
}
