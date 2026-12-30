#include "Demo/StartEventFactoryCreate.hpp"

#include "Demo/StartEvent.hpp"
#include "Demo/StartEventBattleShip.hpp"
#include "Demo/StartEventDoor.hpp"
#include "Demo/StartEventFirstStage.hpp"
#include "Demo/StartEventLuigiPrison.hpp"
#include "MapObj/StartEventHurryUp.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

StartEvent* rp::createStartEventBattleShip(const char* name)
{
    return new StartEventBattleShip(name);
}

StartEvent* rp::createStartEventDoor(const char* name)
{
    return new StartEventDoor(name);
}

StartEvent* rp::createStartEventHurryUp(const char* name)
{
    return new StartEventHurryUp(name);
}

StartEvent* rp::createStartEventFirstStage(const char* name)
{
    return new StartEventFirstStage(name);
}

StartEvent* rp::createStartEventLuigiPrison(const char* name)
{
    return new StartEventLuigiPrison(name);
}
