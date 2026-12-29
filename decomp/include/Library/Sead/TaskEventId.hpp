#pragma once

#include "Types.hpp"

enum TaskEventId : u8
{
    cTaskEventId_Return = 0,
    cTaskEventId_SwitchFrom = 1,
    cTaskEventId_SwitchTo = 2,
    cTaskEventId_FadeInStart = 4,
};
