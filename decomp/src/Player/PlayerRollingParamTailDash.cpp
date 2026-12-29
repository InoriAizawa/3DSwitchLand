#include "Player/PlayerRollingParamTailDash.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamTailDash::getActionName()
{
    return "RollingShort";
}

f32 PlayerRollingParamTailDash::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailDashStartSpeed();
}

f32 PlayerRollingParamTailDash::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailDashFrontBrakeRate();
}

f32 PlayerRollingParamTailDash::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailDashSideAccel();
}

f32 PlayerRollingParamTailDash::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingTailDashBrakeStartFrame();
}

f32 PlayerRollingParamTailDash::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailDashSideSpeedMax();
}

f32 PlayerRollingParamTailDash::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailDashSideBrakeRate();
}

const char* PlayerRollingParamTailDash::getWearBoxActionName()
{
    return "RollingShortPropeller";
}
