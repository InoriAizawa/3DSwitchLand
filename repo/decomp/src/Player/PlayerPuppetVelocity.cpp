#include "Camera/SceneCameraUtil.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerProperty.hpp"

void PlayerPuppet::setVelocity(const sead::Vector3f& velocity)
{
    PlayerProperty* property = mPlayer->getProperty();
    property->mVelocity.x = velocity.x;
    property->mVelocity.y = velocity.y;
    property->mVelocity.z = velocity.z;
}

bool PlayerPuppet::start()
{
    bool isStarted = mPlayer->startPuppet();
    if (isStarted) {
        PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
        modelHolder->showModel();
        isStarted = true;
        mIsActive = isStarted;
    }
    return isStarted;
}
