#include "Effect/EffectObjLiftLiner.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EffectObjLiftLiner::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, info);
    al::initActorEffectKeeper(this, info, "EffectObjLiftLiner");
    initRailKeeper(info);
    al::initExecutorMapObjMovement(this, info);
    al::setSyncRailToStart(this);
    makeActorAppeared();
    field<u8>(this, 0x5D) = 0;
}

void EffectObjLiftLiner::control()
{
    if (field<u8>(this, 0x5D) == 0) {
        field<u8>(this, 0x5D) = 1;
        al::emitEffect(&((al::IUseEffectKeeper&)*this), "Line", NULL);
        return;
    }
    if (!al::isRailReachedEnd(this)) {
        al::moveSyncRail(this, 100.0f);
        return;
    }
    kill();
}

EffectObjLiftLiner::EffectObjLiftLiner(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

bool al::isRailReachedEnd(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->isReachedEnd();
}
