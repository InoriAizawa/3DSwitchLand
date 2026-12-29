#include "Player/PlayerAttackMsg.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool al::isInWater(const sead::Vector3f& position)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    s32 v = (s32)liveActorKit->mAreaObjDirector->findAreaObj("WaterArea", position);
    if (v != 0) v = 1;
    return v;
}

bool rp::tryStartHitReactionByTailAttack(u32 msg, al::HitSensor* self, al::HitSensor* other)
{
    bool v = al::isMsgPlayerTailAttack(msg);
    if (v) {
        rp::startHitReactionAttackerByMsg(msg, self, other);
        v = true;
    }
    return v;
}

bool al::isMsg21(u32 msg)
{
    return (s32)msg == 0x15 ? 1 : 0;
}

bool al::isMsg34(u32 msg)
{
    return (s32)msg == 0x22 ? 1 : 0;
}

bool al::isMsg53(u32 msg)
{
    return (s32)msg == 0x35 ? 1 : 0;
}

bool al::isMsgPlayerRollingAttack(u32 msg)
{
    return (s32)msg == 0xD ? 1 : 0;
}

bool rp::isMsgPlayerTailAttackBelow(u32 msg, al::HitSensor* other, al::HitSensor* self, f32 offsetY)
{
    s32 isBelow = al::isMsgPlayerTailAttack(msg);
    if (isBelow != 0) {
        sead::Vector3f* vector3f = &al::getActorTrans(other);
        f32 y = vector3f->y;
        sead::Vector3f* vector3f2 = &al::getActorTrans(self);
        isBelow = y - (vector3f2->y - offsetY) >= 90.0f ? 0 : 1;
    }
    return isBelow;
}

bool rp::isMsgHipDrop5Or8(u32 msg)
{
    return (s32)msg == 5 || (s32)msg == 8 ? 1 : 0;
}
