#include "Demo/StartEvent.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

StartEvent::StartEvent(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

bool StartEvent::isDrawDemoOnly()
{
    return true;
}

bool StartEvent::isUseCinemaFrame()
{
    return false;
}

bool StartEvent::isUpdateDemoOnly()
{
    return true;
}

s32 StartEvent::getWipeOpenStep()
{
    return 0;
}

// Whether the player's shadow and the player are drawn before the shadows of the other actors, so that those fall on the player, too.
bool StartEvent::isDrawPlayerShadowFirst()
{
    return false;
}
