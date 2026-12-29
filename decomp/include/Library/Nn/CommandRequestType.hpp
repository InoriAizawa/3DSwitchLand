#pragma once

#include "Types.hpp"

enum CommandRequestType : u8
{
    cCommandRequestType_Dma = 0,
    cCommandRequestType_Draw = 1,
    cCommandRequestType_MemoryFill = 2,
    cCommandRequestType_DisplayTransfer = 3,
    cCommandRequestType_TextureCopy = 4,
};
