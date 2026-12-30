#include "Library/Camera/SceneCameraUp.hpp"

#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"

sead::Vector3f& al::getSceneCameraUp()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    return liveActorKit_->mSceneCameraInfo->mLookAtCamera->mUp;
}
