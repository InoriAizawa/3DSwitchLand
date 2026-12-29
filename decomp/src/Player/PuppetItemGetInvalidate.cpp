#include "Player/PuppetItemGetInvalidate.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraRotator.hpp"
#include "Player/PlayerBindPuppet.hpp"

void rp::invalidatePuppetItemGet(PlayerBindPuppet* puppet)
{
    puppet->invalidateItemGet();
}

bool al::isCameraRotatorNeutral()
{
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    al::CameraRotator* rotator = cameraDirector->mRotator;
    return rotator->mIsEnable && rotator->mDirection == 0 ? 1 : 0;
}
