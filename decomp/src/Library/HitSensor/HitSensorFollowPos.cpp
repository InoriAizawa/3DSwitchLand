#include "Enemy/HitSensor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::HitSensor::setFollowPosPtr(sead::Vector3f* followPos)
{
    mFollowPos = followPos;
    mFollowMtx = NULL;
}
