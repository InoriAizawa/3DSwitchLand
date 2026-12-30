#include "MapObj/KoopaPillarBreakModel.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaPillarBreakModelNrvBreak.hpp"
#include "Library/Nerve/KoopaPillarBreakModelNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void KoopaPillarBreakModel::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, mArchiveName, NULL);
    al::initNerve(this, &sKoopaPillarBreakModelNrvWait, 0);
    makeActorDead();
}

void KoopaPillarBreakModel::appear()
{
    sead::Vector3f breakDir;
    al::copyPose(this, mPillar);
    al::getRandomVector(&breakDir, 1.0f);
    al::turnQuatToDirection(this, breakDir, 180.0f);
    al::tryStartAction(this, "Break");
    al::setNerve(this, &sKoopaPillarBreakModelNrvBreak);
    al::invalidateClipping(this);
    makeActorAppeared();
}

KoopaPillarBreakModel::KoopaPillarBreakModel(al::LiveActor* pillar, const char* name, const char* archiveName)
    : al::MapObjActor(name)
{
    mPillar = pillar;
    mArchiveName = archiveName;
}

void KoopaPillarBreakModelNrvWait::execute(al::NerveKeeper* a1)
{

}

void KoopaPillarBreakModelNrvBreak::execute(al::NerveKeeper* a1)
{
    KoopaPillarBreakModel* host = (KoopaPillarBreakModel*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    host->kill();
}
