#pragma once

#include "Types.hpp"

enum MessageTagResult
{
    cMessageTagResult_Default = 0,
    cMessageTagResult_NoCharSpace = 1,
    cMessageTagResult_CharSpace = 2,
    cMessageTagResult_NextLine = 3,
    cMessageTagResult_End = 4,
};
