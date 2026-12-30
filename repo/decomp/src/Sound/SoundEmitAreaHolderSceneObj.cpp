#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Sound/SoundEmitAreaHolder.hpp"

void SoundEmitAreaHolder::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    mAreaGroup = al::getAreaObjGroup("SoundEmitArea");
    makeActorAppeared();
}
