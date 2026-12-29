#include "Player/PlayerRollingParamTailSquat.hpp"

#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

const char* PlayerRollingParamTailSquat::getActionName()
{
    return "RollingShort";
}

f32 PlayerRollingParamTailSquat::getStartSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSquatStartSpeed();
}

f32 PlayerRollingParamTailSquat::getFrontBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSquatFrontBrakeRate();
}

f32 PlayerRollingParamTailSquat::getSideAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSquatSideAccel();
}

f32 PlayerRollingParamTailSquat::getBrakeStartFrame()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return (f32)(u32)playerConst->getRollingTailSquatBrakeStartFrame();
}

f32 PlayerRollingParamTailSquat::getSideSpeedMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSquatSideSpeedMax();
}

f32 PlayerRollingParamTailSquat::getSideBrakeRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getRollingTailSquatSideBrakeRate();
}

const char* PlayerRollingParamTailSquat::getWearBoxActionName()
{
    return "RollingShortPropeller";
}
