#include "Player/PlayerRollingParamSlide.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamSlide::getActionName()
{
    return "Rolling";
}

f32 PlayerRollingParamSlide::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSlideStartSpeed();
}

f32 PlayerRollingParamSlide::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSlideFrontBrakeRate();
}

f32 PlayerRollingParamSlide::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSlideSideAccel();
}

f32 PlayerRollingParamSlide::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingSlideBrakeStartFrame();
}

f32 PlayerRollingParamSlide::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSlideSideSpeedMax();
}

f32 PlayerRollingParamSlide::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingSlideSideBrakeRate();
}

const char* PlayerRollingParamSlide::getWearBoxActionName()
{
    return "RollingPropeller";
}
