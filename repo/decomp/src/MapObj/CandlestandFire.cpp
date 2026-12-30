#include "MapObj/CandlestandFire.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Effect/EffectKeeperEmit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CandlestandFireNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CandlestandFire::endClipped()
{
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
    al::LiveActor::endClipped();
}

void CandlestandFire::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorName(self, "Body")) return;
    al::sendMsg50(other, self);
}

void CandlestandFire::startClipped()
{
    al::deleteEffect(&((al::IUseEffectKeeper&)*this), "Wait");
    al::LiveActor::startClipped();
}

void CandlestandFire::init(const al::ActorInitInfo& info)
{
    sead::Vector3f sensorOffset;
    s32 isUseSensor[1];
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, info);
    al::initActorSeKeeper(this, sead::SafeString("CandlestandFire"), 4, NULL, NULL);
    field<u8>(isUseSensor, 0x0) = 1;
    al::tryGetArg0((bool*)isUseSensor, info);
    if (field<u8>(isUseSensor, 0x0) != 0) {
        al::initHitSensor(this, 1);
        sensorOffset.x = 0.0f;
        sensorOffset.y = 20.0f;
        sensorOffset.z = 0.0f;
        al::addHitSensorEnemy(this, "Body", 8, sensorOffset, 45.0f);
    }
    al::initActorEffectKeeper(this, info, "CandlestandFire");
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
    al::initNerve(this, &sCandlestandFireNrvWait, 0);
    al::initActorClipping(this, info);
    al::setClippingInfo(this, NULL, 250.0f);
    al::initExecutorMapObjMovement(this, info);
    makeActorAppeared();
}

CandlestandFire::CandlestandFire(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void CandlestandFireNrvWait::execute(al::NerveKeeper* a1)
{
    al::holdSeByName(&((al::IUseAudioKeeper&)*((CandlestandFire*)a1->mHost)), "SeOjLvCandleBurning", 2);
}
