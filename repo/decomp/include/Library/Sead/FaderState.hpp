#pragma once

#include "Types.hpp"

enum FaderState : u8
{
    cFaderState_None = 0,
    cFaderState_FadeOut = 1,
    cFaderState_Wait = 2,
    cFaderState_FadeIn = 3,
};
