#include "Camera/SceneCameraUtil.hpp"

#include "Input/MicLevelInput.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/SoundSystem.hpp"

void PlayerPuppet::hide()
{
    PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
    modelHolder->hideModel();
}

al::CameraDirector* al::getCameraDirector()
{
    return (al::CameraDirector*)al::getSceneObj(cSceneObjId_CameraDirector);
}

MicLevelInput* getMicLevelInput()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mMicInput;
}

void sead::Camera::worldPosToScreenPos(sead::Vector2f* out, const sead::Vector3f& worldPos, const sead::Projection& projection, const sead::Viewport& viewport)
{
    sead::Vector3f vector;
    transformVector(&vector, &mMatrix, (sead::Vector3f*)&worldPos);
    ((sead::Projection&)projection).cameraPosToScreenPos(out, vector, viewport);
}

sead::LookAtCamera* al::getSceneLookAtCamera()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return liveActorKit2->mSceneCameraInfo->mLookAtCamera;
}

sead::PerspectiveProjection* al::getSceneProjection()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return liveActorKit2->mSceneCameraInfo->mProjection;
}
