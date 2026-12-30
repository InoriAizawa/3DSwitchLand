#include "Player/PlayerActionConditionCountdown.hpp"

#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionConditionCountdown::isMet()
{
    s32 frame = mCountdown->mFrame;
    if (frame != 0) frame = 1;
    return frame;
}

PlayerActionConditionCountdown::PlayerActionConditionCountdown(PlayerCountdown* countdown)
{
    mCountdown = countdown;
}
