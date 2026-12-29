#pragma once

#include "Types.hpp"

enum ThreadState
{
    cThreadState_Initialized = 0,
    cThreadState_Running = 1,
    cThreadState_Quitting = 2,
    cThreadState_Terminated = 3,
    cThreadState_Released = 4,
};
