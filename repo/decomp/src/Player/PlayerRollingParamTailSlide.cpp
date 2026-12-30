#include "Player/PlayerRollingParamTailSlide.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamTailSlide::getActionName()
{
    return "RollingShort";
}

f32 PlayerRollingParamTailSlide::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSlideStartSpeed();
}

f32 PlayerRollingParamTailSlide::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSlideFrontBrakeRate();
}

f32 PlayerRollingParamTailSlide::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSlideSideAccel();
}

f32 PlayerRollingParamTailSlide::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingTailSlideBrakeStartFrame();
}

f32 PlayerRollingParamTailSlide::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSlideSideSpeedMax();
}

f32 PlayerRollingParamTailSlide::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSlideSideBrakeRate();
}

const char* PlayerRollingParamTailSlide::getWearBoxActionName()
{
    return "RollingShortPropeller";
}
