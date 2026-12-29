#include "Player/PlayerBoomerangThrowByHost.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangParam.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void PlayerBoomerang::throwByHost(al::LiveActor* host)
{
    sead::Vector3f velocity;
    sead::Vector3f vector;
    sead::Vector3f frontDir;
    appear();
    mHost = host;
    al::attachToJointAndUpdate(this, host, "HandR");
    al::updateHitSensors(this);
    al::setColliderRadius(this, mColliderRadius);
    al::calcFrontDir(&frontDir, mHost);
    f32 speed = *mParam->mSpeed;
    vector.setMul(frontDir, speed);
    velocity = vector;
    startThrow(sead::Vector3f::zero, sead::Quatf::unit, velocity);
}
