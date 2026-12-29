#include "Library/Sead/TickTimeParts.hpp"

#include "Library/Sead/TickTime.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

sead::TickTime::TickTime()
{
    s32 tickHigh;
    s32 tickLow = svc<0x28, 0x0>(tickHigh);
    mTickLow = tickLow;
    mTickHigh = tickHigh;
}

void* nn::os::getDeviceMemoryAddress()
{
    return (void*)sDeviceMemoryAddress;
}
