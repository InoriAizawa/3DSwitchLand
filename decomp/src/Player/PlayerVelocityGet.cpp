#include "Player/PlayerVelocityGet.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/GetPlayerActor.hpp"

sead::Vector3f* rp::getPlayerVelocity()
{
    return &((PlayerActor*)getPlayerActor())->getProperty()->mVelocity;
}
