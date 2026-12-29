#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSuperStarDashCounter.hpp"
#include "Types.hpp"

PlayerSuperStarDashCounter::PlayerSuperStarDashCounter()
{
    mFrame = 0;
    mActionGraph = NULL;
    mSuperStar = NULL;
    mInput = NULL;
    mProperty = NULL;
}

bool PlayerSuperStarDashCounter::isDashFrameMax()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 superStarDashFrameMax = playerConst->getSuperStarDashFrameMax();
    return (u32)superStarDashFrameMax <= mFrame ? 1 : 0;
}

f32 PlayerSuperStarDashCounter::getDashRate()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 superStarDashFrameMax = playerConst->getSuperStarDashFrameMax();
    f32 x = (f32)(u32)mFrame / (f32)(u32)superStarDashFrameMax;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    return x;
}
