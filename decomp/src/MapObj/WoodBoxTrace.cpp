#include "MapObj/WoodBoxTrace.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WoodBoxTraceNrvWait.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void WoodBoxTrace::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "WoodBoxTrace", NULL);
    al::initNerve(this, &sWoodBoxTraceNrvWait, 0);
    al::rotateQuatYDirDegree(this, al::getRandom(-180.0f, 180.0f));
    makeActorDead();
}

void WoodBoxTrace::appear()
{
    al::LiveActor::appear();
}

WoodBoxTrace::WoodBoxTrace(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void al::rotateQuatYDirDegree(al::LiveActor* actor, f32 degree)
{
    sead::Quatf* quatf = al::getQuatPtr(actor);
    al::rotateQuatYDirDegree(quatf, *quatf, degree);
}

void WoodBoxTraceNrvWait::execute(al::NerveKeeper* a1)
{

}
