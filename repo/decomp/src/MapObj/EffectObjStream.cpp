#include "MapObj/EffectObjStream.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EffectObjStreamNrvWait.hpp"
#include "Library/Nerve/EffectObjSwitchNrvOn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/EffectObjSwitch.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjStream::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTRSV(this);
    al::initActorSRT(this, info);
    al::initActorEffectKeeper(this, info, "EffectObjStream");
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "EffectObjStream", &mEffectMtx);
    al::makeMtxSRT(&mEffectMtx, this);
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sEffectObjStreamNrvWait, 0);
    makeActorAppeared();
}

EffectObjStream::EffectObjStream(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void EffectObjSwitch::onSwitchOn()
{
    if (al::isNerve(this, &sEffectObjSwitchNrvOn)) return;
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Wait", NULL);
    al::setNerve(this, &sEffectObjSwitchNrvOn);
}

void EffectObjStreamNrvWait::execute(al::NerveKeeper* a1)
{
    EffectObjStream* host = (EffectObjStream*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::emitEffect(&((al::IUseEffectKeeper&)*host), "EffectObjStream", NULL);
}
