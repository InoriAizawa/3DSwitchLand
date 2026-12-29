#include "Player/PlayerRollingParamSquat.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamSquat::getActionName()
{
    return "RollingShort";
}

f32 PlayerRollingParamSquat::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSquatStartSpeed();
}

f32 PlayerRollingParamSquat::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSquatFrontBrakeRate();
}

f32 PlayerRollingParamSquat::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSquatSideAccel();
}

f32 PlayerRollingParamSquat::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingSquatBrakeStartFrame();
}

f32 PlayerRollingParamSquat::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSquatSideSpeedMax();
}

f32 PlayerRollingParamSquat::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSquatSideBrakeRate();
}

const char* PlayerRollingParamSquat::getWearBoxActionName()
{
    return "RollingShortPropeller";
}
