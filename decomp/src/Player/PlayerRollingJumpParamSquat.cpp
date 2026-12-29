#include "Player/PlayerRollingJumpParamSquat.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

f32 PlayerRollingJumpParamSquat::getGravityAccel(f32 upSpeed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSquatGravityAccel();
}

f32 PlayerRollingJumpParamSquat::getUpSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSquatUpSpeed();
}

const char* PlayerRollingJumpParamSquat::getActionName()
{
    return "RollingAirShort";
}

f32 PlayerRollingJumpParamSquat::getFrontSpeed(f32 speed)
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingJumpSquatFrontSpeed();
}
