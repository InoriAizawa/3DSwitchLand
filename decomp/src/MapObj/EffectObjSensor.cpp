#include "MapObj/EffectObjSensor.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EffectObjSensorNrvEmit.hpp"
#include "Library/Nerve/EffectObjSensorNrvWait.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool EffectObjSensor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isNerve(this, &sEffectObjSensorNrvWait);
    if (v) {
        v = rp::isMsgEnemyAttack(msg);
        if (v) {
            al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
            al::setNerve(this, &sEffectObjSensorNrvEmit);
            v = true;
        }
    }
    return v;
}

void EffectObjSensor::init(const al::ActorInitInfo& info)
{
    const char* b10;
    al::initActor(this, info);
    al::initNerve(this, &sEffectObjSensorNrvWait, 0);
    al::tryGetObjectName(&b10, info);
    al::initActorEffectKeeper(this, info, b10);
    al::makeMtxSRT(&mBaseMtx, this);
    makeActorAppeared();
}

EffectObjSensor::EffectObjSensor(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
}

sead::Matrix34f* EffectObjSensor::getBaseMtx()
{
    return &mBaseMtx;
}

void EffectObjSensorNrvEmit::execute(al::NerveKeeper* a1)
{
    EffectObjSensor* host = (EffectObjSensor*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x3C)) return;
    al::setNerve(host, &sEffectObjSensorNrvWait);
}

void EffectObjSensorNrvWait::execute(al::NerveKeeper* a1)
{

}
