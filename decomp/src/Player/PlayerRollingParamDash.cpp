#include "Player/PlayerRollingParamDash.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamDash::getActionName()
{
    return "Rolling";
}

f32 PlayerRollingParamDash::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingDashStartSpeed();
}

f32 PlayerRollingParamDash::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingDashFrontBrakeRate();
}

f32 PlayerRollingParamDash::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingDashSideAccel();
}

f32 PlayerRollingParamDash::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingDashBrakeStartFrame();
}

f32 PlayerRollingParamDash::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingDashSideSpeedMax();
}

f32 PlayerRollingParamDash::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingDashSideBrakeRate();
}

const char* PlayerRollingParamDash::getWearBoxActionName()
{
    return "RollingPropeller";
}
