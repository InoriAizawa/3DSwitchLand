#pragma once

#include "Types.hpp"

enum CflResult
{
    cCflResult_Success = 0,
    cCflResult_NotInitialized = 1,
    cCflResult_InvalidParam = 2,
    cCflResult_Canceled = 3,
    cCflResult_NoDatabase = 4,
    cCflResult_InvalidData = 6,
    cCflResult_NotFound = 8,
    cCflResult_Recreated = 9,
    cCflResult_Busy = 10,
    cCflResult_FileError = 11,
};
