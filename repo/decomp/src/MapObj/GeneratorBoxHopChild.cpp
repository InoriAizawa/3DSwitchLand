#include "MapObj/GeneratorBoxHopChild.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorBoxHopChildNrvDisappear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GeneratorBoxHop.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GeneratorBoxHopChild::init(const al::ActorInitInfo& info)
{
    s32 b1c;
    al::initActorWithArchiveName(this, info, "GeneratorBoxChild", NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::initNerve(this, &sGeneratorBoxHopChildNrvDisappear, 0);
    b1c = -1;
    al::tryGetArg0(&b1c, info);
    makeActorDead();
}

GeneratorBoxHopChild::GeneratorBoxHopChild(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mInitTrans.z = sead::Vector3f::zero.z;
    mInitTrans.x = x5;
    mInitTrans.y = y;
}

void GeneratorBoxHopChildNrvDisappear::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHopChild* host = (GeneratorBoxHopChild*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "DisAppear");
        al::invalidateCollisionParts(host);
    }
    if (!al::isActionEnd(host)) return;
    host->kill();
}
