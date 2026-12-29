#include "MapObj/BlockRoulette.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockRouletteNrvEnd.hpp"
#include "Library/Nerve/BlockRouletteNrvRoulette.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateRoulette.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

bool BlockRoulette::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isNerve(this, &sBlockRouletteNrvEnd) && mHitSeInterval <= 0) {
        if (al::isMsgUpperPunch(msg)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjBlockHittedHeadSolid");
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDummyForVoiceStop");
            mHitSeInterval = 3;
        }
        if (al::isMsgPlayerRollingAttack(msg)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjBlockHittedHeadSolid");
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDummyForVoiceStop");
            mHitSeInterval = 3;
        }
    }
    return mStateRoulette->receiveMsg(msg, other, self);
}

void BlockRoulette::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sBlockRouletteNrvRoulette, 1);
    BlockStateRoulette* p = new BlockStateRoulette(this, info, false);
    mStateRoulette = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sBlockRouletteNrvRoulette, "BlockRoulette");
    makeActorAppeared();
}

void BlockRoulette::control()
{
    s32 hitSeInterval = mHitSeInterval;
    if (hitSeInterval > 0) mHitSeInterval = hitSeInterval - 1;
}

BlockRoulette::BlockRoulette(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateRoulette = NULL;
    mHitSeInterval = 0;
}

void BlockRouletteNrvRoulette::execute(al::NerveKeeper* a1)
{
    BlockRoulette* host = (BlockRoulette*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::updateNerveState(host)) return;
    al::setNerve(host, &sBlockRouletteNrvEnd);
}

void BlockRouletteNrvEnd::execute(al::NerveKeeper* a1)
{

}
