#include "Library/Light/DefaultActorLight.hpp"

#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/Scene.hpp"

void al::sendDefaultActorLight(const ActorLightType& lightType)
{
    ActorLightType newLightType;
    if (al::getLightDirector()) {
        newLightType = lightType;
        al::getLightDirector()->setDefaultLight(newLightType);
        al::getLightDirector()->sendLight();
    }
}
