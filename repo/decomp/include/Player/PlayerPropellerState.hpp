#pragma once

#include "Types.hpp"

enum PlayerPropellerState
{
    cPlayerPropellerState_WaitRise = 0,
    cPlayerPropellerState_Brake = 1,
    cPlayerPropellerState_Rise = 2,
    cPlayerPropellerState_Float = 3,
    cPlayerPropellerState_Fall = 4,
    cPlayerPropellerState_WaitFloat = 5,
};
