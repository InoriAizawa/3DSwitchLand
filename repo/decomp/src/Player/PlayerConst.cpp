#include "Player/PlayerConst.hpp"

#include "Types.hpp"

extern f32 data_003EFB1C;
extern s32 data_003EFB20;
extern s32 data_003EFB24;
extern f32 data_003EFB54;
extern f32 data_003EFB58;
extern s32 data_003EFB5C;
extern f32 data_003EFB78;
extern s32 data_003EFDA0;

f32 PlayerConst::getJumpSpeedWalk()
{
    return data_003EFB58;
}

u32 PlayerConst::getBrakeFrame()
{
    return data_003EFB20;
}

f32 PlayerConst::getJumpSpeedStand()
{
    return data_003EFB54;
}

f32 PlayerConst::getDashSpeedMax()
{
    return data_003EFB1C;
}

u32 PlayerConst::getDashBrakeFrame()
{
    return data_003EFB24;
}

u32 PlayerConst::getJumpHoldFrame()
{
    return data_003EFB5C;
}

f32 PlayerConst::getJumpSpeedDashAddRate()
{
    return data_003EFB78;
}

s32 PlayerConst::getBrakeStopFrame()
{
    return data_003EFDA0;
}
