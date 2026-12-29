#include "MapObj/PunpunStageDamageLineParts.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/PunpunStageDamageLineNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PunpunStageDamageLine.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PunpunStageDamageLine::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sPunpunStageDamageLineNrvWait) || !al::isSensorPlayer(other)) return;
    al::sendMsg50(other, self);
}

void PunpunStageDamageLine::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::initActor(this, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    sead::Vector3f* vector3f3 = &al::getFront(this);
    vector.setMul(*vector3f3, mLength);
    vector2 = vector;
    vector3.setAdd(*vector3f2, vector2);
    f32 x16 = vector3.x;
    f32 y = vector3.y;
    f32 z = vector3.z;
    mStart.x = vector3f->x;
    mStart.y = vector3f->y;
    mStart.z = vector3f->z;
    mEnd.x = x16;
    mEnd.y = y;
    mEnd.z = z;
    al::initNerve(this, &sPunpunStageDamageLineNrvWait, 0);
    makeActorAppeared();
}

PunpunStageDamageLine::PunpunStageDamageLine(f32 length)
    : al::MapObjActor("\211\212\203\132\203\117\203\201\203\223\203\147" /* 炎セグメント */)
{
    mLength = length;
    mStart = *&sead::Vector3f::zero;
    mEnd = *&sead::Vector3f::ex;
}

// The segment is its start and its end; the rate says how far along it the nearest point is.
f32 al::calcSquaredDistanceToSegment(const sead::Vector3f& pos, sead::Vector3f* segment, f32* rate)
{
    sead::Vector3f startToEnd;
    sead::Vector3f startToPos;
    f32 nearestX;
    f32 nearestY;
    f32 nearestZ;
    startToEnd.setSub(*(sead::Vector3f*)((u8*)segment + 0xC), *segment);
    startToPos.setSub(pos, *segment);
    f32 x9 = startToEnd.x;
    f32 y = startToEnd.y;
    f32 z = startToEnd.z;
    f32 nearestRate = 0.0f;
    f32 dot = startToPos.x * x9 + startToPos.y * y + startToPos.z * z;
    if (!(dot <= nearestRate)) {
        f32 squaredLength = x9 * x9 + y * y + z * z;
        if (!(dot >= squaredLength)) {
            nearestRate = dot / squaredLength;
            f32 x13 = segment->x;
            f32 y2 = segment->y;
            f32 z2 = segment->z;
            nearestX = x13 + (field<f32>(segment, 0xC) - x13) * nearestRate;
            nearestY = y2 + (field<f32>(segment, 0x10) - y2) * nearestRate;
            nearestZ = z2 + (field<f32>(segment, 0x14) - z2) * nearestRate;
        } else {
            nearestX = field<f32>(segment, 0xC);
            nearestRate = 1.0f;
            nearestY = field<f32>(segment, 0x10);
            nearestZ = field<f32>(segment, 0x14);
        }
    } else {
        nearestX = segment->x;
        nearestY = segment->y;
        nearestZ = segment->z;
    }
    if (rate) *rate = nearestRate;
    f32 x15 = nearestX - pos.x;
    f32 x16 = nearestY - pos.y;
    f32 x17 = nearestZ - pos.z;
    return x15 * x15 + x16 * x16 + x17 * x17;
}

void PunpunStageDamageLineNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    f32 rateBuffer;
    sead::Vector3f nearestPos;
    sead::Vector3f vector;
    PunpunStageDamageLine* host = (PunpunStageDamageLine*)a1->mHost;
    rateBuffer = 0.0f;
    al::calcSquaredDistanceToSegment(rp::getPlayerTrans(), &host->mStart, &rateBuffer);
    f32 rate = rateBuffer;
    vector.setMul(host->mStart, 1.0f - rate);
    vector3 = vector;
    vector4.setMul(host->mEnd, rate);
    vector2 = vector4;
    vector5.setAdd(vector3, vector2);
    nearestPos = vector5;
    al::setTrans(host, nearestPos);
}
