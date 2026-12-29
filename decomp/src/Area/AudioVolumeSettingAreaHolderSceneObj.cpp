#include "Area/AudioVolumeSettingAreaHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"

void AudioVolumeSettingAreaHolder::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    al::initExecutorMapObjMovement(this, info);
    mAreaObjGroup = al::getAreaObjGroup("AudioVolumeSettingArea");
    makeActorAppeared();
}
