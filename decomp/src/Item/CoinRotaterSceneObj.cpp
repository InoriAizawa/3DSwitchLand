#include "Item/CoinRotaterTypes.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"

void CoinRotater::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    makeActorAppeared();
}
