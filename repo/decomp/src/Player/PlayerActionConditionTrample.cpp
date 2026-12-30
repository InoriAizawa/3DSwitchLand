#include "Player/PlayerActionConditionTrample.hpp"

#include "Player/PlayerParts.hpp"
#include "Player/PlayerSensorTrigger.hpp"

bool PlayerActionConditionTrample::isMet()
{
    return mTrigger->isOn(cPlayerSensorTrigger_Trample);
}
