#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerTrigger::isOn(PlayerCollisionTrigger trigger)
{
    s32 flag = unk4 & lsl(1, trigger);
    if (flag != 0) flag = 1;
    return flag;
}
