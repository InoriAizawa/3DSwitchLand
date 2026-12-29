#include "Library/LiveActor/BreakModel.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__NrvBreakModel__BreakModelNrvBreak.hpp"
#include "Library/Nerve/al__NrvBreakModel__BreakModelNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::BreakModel::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, mArchiveName, NULL);
    al::initNerve(this, &sBreakModelNrvWait, 0);
    al::invalidateClipping(this);
    makeActorDead();
}

void al::BreakModel::appear()
{
    sead::Matrix34f* parentMtx = mParentMtx;
    if (!parentMtx) {
        al::copyPose(this, mParentActor);
    } else {
        al::updatePoseMtx(this, parentMtx);
    }
    const char* actionName = mActionName;
    if (actionName) al::tryStartAction(this, actionName);
    al::setNerve(this, &sBreakModelNrvBreak);
    al::LiveActor::makeActorAppeared();
}

al::BreakModel::BreakModel(al::LiveActor* parent, const char* name, const char* archiveName, sead::Matrix34f* parentMtx, const char* actionName)
    : al::LiveActor(name)
{
    mParentActor = parent;
    mParentMtx = parentMtx;
    mArchiveName = archiveName;
    mActionName = actionName;
}

void al::NrvBreakModel::BreakModelNrvWait::execute(al::NerveKeeper* a1)
{

}

void al::NrvBreakModel::BreakModelNrvBreak::execute(al::NerveKeeper* a1)
{
    al::BreakModel* host = (al::BreakModel*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    host->kill();
}
