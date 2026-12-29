#include "Math/Vector.hpp"
#include "Player/PlayerCameraPosition.hpp"

PlayerCameraPosition::PlayerCameraPosition()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
}

sead::Vector3f& PlayerCameraPosition::getPosition()
{
    return mPosition;
}
