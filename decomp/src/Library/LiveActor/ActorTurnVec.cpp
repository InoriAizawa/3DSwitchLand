#include "Library/LiveActor/ActorTurnVec.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::turnVecToTarget(al::LiveActor* actor, sead::Vector3f* vec, const sead::Vector3f& target, f32 degree)
{
    sead::Vector3f toTarget;
    sead::Vector3f toTargetTmp;
    toTargetTmp.setSub(target, al::getTrans(actor));
    toTarget = toTargetTmp;
    f32 cosLimit = cosF(degree * 0.017453292f);
    return al::turnVecToVecCosOnPlane(vec, toTarget, al::getGravity(actor), cosLimit);
}

al::LiveActor* rp::getPlayerCurrentModel(al::HitSensor* playerSensor)
{
    s32 modelHolder = field<s32>(playerSensor->mParentActor, 0xA4);
    return (al::LiveActor*)field<s32>(modelHolder, field<s32>(modelHolder, 0x2C) * 4 + 0x10);
}
