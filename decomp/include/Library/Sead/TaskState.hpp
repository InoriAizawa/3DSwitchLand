#pragma once

#include "Types.hpp"

enum TaskState : u8
{
    cTaskState_Created = 0,
    cTaskState_Prepare = 1,
    cTaskState_PrepareDone = 2,
    cTaskState_Sleep = 3,
    cTaskState_Running = 4,
    cTaskState_Dying = 5,
    cTaskState_Destroyable = 6,
    cTaskState_Dead = 7,
};
