#include "Player/PlayerRollingJumpParamSlide.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerRollingJumpParamSlide::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSlideGravityAccel();
}

f32 PlayerRollingJumpParamSlide::getUpSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSlideUpSpeed();
}

const char* PlayerRollingJumpParamSlide::getActionName()
{
    return "RollingAirShort";
}

f32 PlayerRollingJumpParamSlide::getFrontSpeed(f32 speed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSlideFrontSpeed();
}
