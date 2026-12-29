#pragma once

#include "Types.hpp"

enum FileSelectFileState : u8
{
    cFileSelectFileState_New = 0,
    cFileSelectFileState_Play = 1,
    cFileSelectFileState_CopyOverNew = 2,
    cFileSelectFileState_CopyOverPlay = 3,
    cFileSelectFileState_CopySource = 4,
    cFileSelectFileState_Disable = 5,
};
