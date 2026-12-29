#include "Library/Camera/SceneCameraFovy.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

f32 al::getSceneCameraFovyDegree()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    return liveActorKit_->mSceneCameraInfo->mProjection->mFovy * 57.295776f;
}
