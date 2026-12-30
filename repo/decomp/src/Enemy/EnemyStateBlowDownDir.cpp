#include "Enemy/EnemyStateBlowDownDir.hpp"

#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

bool al::isSensorPlayer(al::HitSensor* sensor)
{
    HitSensorType type = sensor->mType;
    return type == cHitSensorType_Player || type == cHitSensorType_PlayerFireBall ? 1 : 0;
}

void EnemyStateBlowDown::setBlowDirFromSensor(al::HitSensor* sensor)
{
    sead::Vector3f front;
    sead::Vector3f* sensorTrans = &al::getActorTrans(sensor);
    al::faceToTarget(mActor, *sensorTrans);
    front = *&sead::Vector3f::ez;
    al::calcFrontDir(&front, mActor);
    f32 x9 = -front.y;
    f32 x10 = -front.z;
    mBlowDir.x = -front.x;
    mBlowDir.y = x9;
    mBlowDir.z = x10;
}

bool rp::isMsgPlayerHipDropAll(u32 msg)
{
    return (s32)msg == 6 || (s32)msg == 9 ? 1 : 0;
}
