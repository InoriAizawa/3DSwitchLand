#include "MapObj/Candlestand.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CandlestandNrvBurn.hpp"
#include "Library/Nerve/CandlestandNrvOff.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Candlestand::endClipped()
{
    if (al::isNerve(this, &sCandlestandNrvBurn)) al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "CandlestandFire", NULL);
    al::LiveActor::endClipped();
}

bool Candlestand::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sCandlestandNrvOff) || !al::isMsgPlayerFireBallAttack(msg)) return false;
    al::startHitReaction(this, "\222\205\211\316" /* 着火 */);
    al::setNerve(this, &sCandlestandNrvBurn);
    return true;
}

void Candlestand::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sCandlestandNrvOff) || !al::isSensorName(self, "Fire")) return;
    al::sendMsg50(other, self);
}

void Candlestand::startClipped()
{
    if (al::isNerve(this, &sCandlestandNrvBurn)) al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "CandlestandFire");
    al::LiveActor::startClipped();
}

void Candlestand::init(const al::ActorInitInfo& info)
{
    s32 burnType;
    al::initActor(this, info);
    burnType = -1;
    al::tryGetArg0(&burnType, info);
    if (burnType == -1) {
        al::initNerve(this, &sCandlestandNrvOff, 0);
    } else {
        al::initNerve(this, &sCandlestandNrvBurn, 0);
        al::emitEffect(&((al::IUseEffectKeeper&)*this), "CandlestandFire", NULL);
    }
    makeActorAppeared();
}

Candlestand::Candlestand(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void CandlestandNrvBurn::execute(al::NerveKeeper* a1)
{
    Candlestand* host = (Candlestand*)a1->mHost;
    if (al::isGreaterEqualStep(host, 0)) {
        if (al::isStep(host, 0)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "CandlestandFire", NULL);
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvCandleBurning", 2);
    }
}

void CandlestandNrvOff::execute(al::NerveKeeper* a1)
{

}
