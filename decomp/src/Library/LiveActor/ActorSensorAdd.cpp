#include "Library/LiveActor/ActorSensorAdd.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

al::HitSensor* al::addHitSensor(al::LiveActor* actor, const char* name, u32 type, u16 maxHitNum, f32 radius, const sead::Vector3f& offset)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    al::HitSensor* hitSensor = hitSensorKeeper->addSensor(actor, name, (HitSensorType)type, radius, maxHitNum, al::getTransPtr(actor), NULL, offset);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mHitSensorDirector->setHitGroup(hitSensor);
    return hitSensor;
}

s32 al::calcHashCode(const char* str)
{
    s32 str2 = (s8)*str;
    s32 v = 0;
    while (str2 != 0) {
        v = v * 0x1F + str2;
        str2 = (s8)str[1];
        str = &str[1];
    }
    return v;
}
