#include "Library/LiveActor/HitSensorKeeperValidate.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Types.hpp"

void al::HitSensorKeeper::validate()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        mSensors[i]->validate();
    }
}
