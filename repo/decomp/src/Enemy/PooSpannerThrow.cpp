#include "Enemy/PooSpanner.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"

void PooSpanner::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::updatePoseQuat(this, quat);
    al::setVelocity(this, velocity);
    al::setScaleAll(this, 0.01f);
    appear();
}
