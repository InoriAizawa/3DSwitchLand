#include "MapObj/Seagull.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/SeagullNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Seagull::init(const al::ActorInitInfo& info)
{
    sead::Vector3f railOffset;
    al::initActor(this, info);
    al::initNerve(this, &sSeagullNrvWait, 0);
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mTurnDegree, info);
    al::calcRailPosAtCoord(&mRailOffset, this, 0.0f);
    railOffset.setSub(al::getTrans(this), mRailOffset);
    mRailOffset = railOffset;
    makeActorAppeared();
}

Seagull::Seagull(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mRailOffset = *&sead::Vector3f::zero;
    mMoveSpeed = 10.0f;
    mTurnDegree = 15.0f;
}

void SeagullNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans;
    sead::Vector3f moveDir;
    sead::Vector3f transWork;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    Seagull* host = (Seagull*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isLoopRail(host)) {
        sead::Vector3f* railDirBack = &al::getRailDir(host);
        dirX = -railDirBack->x;
        dirY = -railDirBack->y;
        dirZ = -railDirBack->z;
    } else {
        sead::Vector3f* railDir = &al::getRailDir(host);
        dirX = railDir->x;
        dirY = railDir->y;
        dirZ = railDir->z;
    }
    moveDir.x = dirX;
    moveDir.y = dirY;
    moveDir.z = dirZ;
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    sead::Vector3f* front = al::getFrontPtr(host);
    al::turnFrontToDirDegreeH(host, front, moveDir, host->mTurnDegree);
    transWork.setAdd(al::getTrans(host), host->mRailOffset);
    trans = transWork;
    al::setTrans(host, trans);
}
