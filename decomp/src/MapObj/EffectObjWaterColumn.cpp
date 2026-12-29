#include "MapObj/EffectObjWaterColumn.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EffectObjWaterColumnNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjWaterColumn::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTRSV(this);
    al::initActorSRT(this, info);
    al::initActorEffectKeeper(this, info, "EffectObjWaterColum");
    al::initActorSeKeeper(this, sead::SafeString("EffectObjWaterColumn"), 4);
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "WaterColum", al::getTransPtr(this));
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sEffectObjWaterColumnNrvAppear, 0);
    makeActorDead();
}

void EffectObjWaterColumn::appear()
{
    al::LiveActor::appear();
    al::setNerve(this, &sEffectObjWaterColumnNrvAppear);
}

EffectObjWaterColumn::EffectObjWaterColumn(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void EffectObjWaterColumnNrvAppear::execute(al::NerveKeeper* a1)
{
    EffectObjWaterColumn* host = (EffectObjWaterColumn*)a1->mHost;
    if (al::isFirstStep(host)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "WaterColum", NULL);
    if (!al::isGreaterStep(host, 0x3C)) return;
    host->kill();
}
