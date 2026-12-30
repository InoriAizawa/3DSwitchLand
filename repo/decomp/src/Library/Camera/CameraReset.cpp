#include "Library/Camera/CameraReset.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraRotator.hpp"

void al::resetCurrentCamera()
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    al::Camera* camera = al::getCurrentCamera();
    cameraDirector->mRotator->resetDirection();
    camera->v5();
}
