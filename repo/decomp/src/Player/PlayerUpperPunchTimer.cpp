#include "Player/PlayerUpperPunchTimer.hpp"

#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Types.hpp"

void PlayerUpperPunchTimer::start(s32 frameNum)
{
    mFrame = 5 - frameNum;
}

void PlayerUpperPunchTimer::update(PlayerTrigger* trigger)
{
    s32 frame = mFrame;
    if (frame < 5) mFrame = frame + 1;
    if (trigger->isOn(cPlayerSensorTrigger_UpperPunch) || trigger->isOn(cPlayerCollisionTrigger_UpperPunch)) mFrame = 0;
}

PlayerUpperPunchTimer::PlayerUpperPunchTimer()
{
    mFrame = 5;
}

bool PlayerUpperPunchTimer::isActive()
{
    return mFrame < 5 ? 1 : 0;
}
