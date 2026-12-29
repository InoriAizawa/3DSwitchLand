#include "Library/Camera/CameraRotateEnable.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraRotator.hpp"
#include "Library/Camera/CameraRotatorParam.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool al::isEnableRotateCamera()
{
    s32 isEnable;
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    al::CameraRotator* rotator = cameraDirector->mRotator;
    if (rotator->mIsEnable && rotator->mParam->mAngleMax != 0.0f && !rp::isInPlayerControlOffArea(rp::getPlayerTrans())) {
        isEnable = 1;
    } else {
        isEnable = 0;
    }
    return isEnable;
}
