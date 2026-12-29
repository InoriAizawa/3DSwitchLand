#include "Library/LiveActor/ActorLightSend.hpp"

#include "Library/Light/DefaultActorLight.hpp"
#include "Library/LiveActor/ActorLightType.hpp"

void al::sendActorLightByType(const ActorLightType& lightType)
{
    ActorLightType b8;
    b8 = lightType;
    al::sendDefaultActorLight(b8);
}
