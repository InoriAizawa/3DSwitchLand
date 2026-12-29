#pragma once

#include "Types.hpp"

enum SoundPauseState : u8
{
    cSoundPauseState_Normal = 0,
    cSoundPauseState_Pausing = 1,
    cSoundPauseState_Paused = 2,
    cSoundPauseState_Unpausing = 3,
};
