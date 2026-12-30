#pragma once

#include "Types.hpp"

enum StreamStartOffsetState : u8
{
    cStreamStartOffsetState_None = 0,
    cStreamStartOffsetState_Waiting = 1,
    cStreamStartOffsetState_Applied = 2,
};
