#pragma once

#include "Types.hpp"

enum FaderMode : u8
{
    cFaderMode_Create = 0,
    cFaderMode_DestroyAndCreate = 1,
    cFaderMode_Switch = 2,
    cFaderMode_PauseAndCreate = 3,
    cFaderMode_DestroyAndReturn = 4,
    cFaderMode_None = 5,
};
