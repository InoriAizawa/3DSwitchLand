#pragma once

#include "Types.hpp"

enum FileLoadState
{
    cFileLoadState_None = 0,
    cFileLoadState_Requested = 1,
    cFileLoadState_Loaded = 2,
    cFileLoadState_Done = 3,
};
