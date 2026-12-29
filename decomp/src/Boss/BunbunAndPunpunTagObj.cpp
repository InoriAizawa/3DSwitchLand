#include "Boss/BunbunAndPunpunTagObj.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/Punpun.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattle.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattleBunbun.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattlePunpun.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvDemo.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void BunbunAndPunpunTagObjNrvDemo::execute(al::NerveKeeper* a1)
{
    ((BunbunAndPunpunTagObj*)a1->mHost)->exeDemoAppear();
}

void BunbunAndPunpunTagObj::init(const al::ActorInitInfo& info)
{
    al::initActorSRT(this, info);
    al::initExecutorEnemyMovement(this, info);
    mCamera = al::initObjectCameraNoPlacementId(this, "Demo");
    s32 linkNum = al::calcLinkChildNum(info);
    for (s32 i = 0; i < linkNum; i++) {
        const char* objectName = al::getLinksActorObjectName(info, i);
        if (!al::isEqualSubString(objectName, "Bunbun")) {
            Punpun* punpun_ = new Punpun(objectName);
            mPunpun = punpun_;
            al::initLinksActor((al::LiveActor*)punpun_, info, i);
            Punpun* punpun7 = mPunpun;
            punpun7->makeActorDead();
        } else {
            Bunbun* bunbun_ = new Bunbun(objectName);
            mBunbun = bunbun_;
            al::initLinksActor((al::LiveActor*)bunbun_, info, i);
            Bunbun* bunbun7 = mBunbun;
            bunbun7->makeActorDead();
        }
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initSwitchDeadOn(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sBunbunAndPunpunTagObjNrvStandBy, 0);
    al::trySyncStageSwitchAppear(this);
}

void BunbunAndPunpunTagObj::kill()
{
    if (al::isOnSwitchDeadOn(&((al::IUseStageSwitch&)*this))) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::LiveActor::kill();
}

BunbunAndPunpunTagObj::BunbunAndPunpunTagObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mCamera = NULL;
    mBunbun = NULL;
    mPunpun = NULL;
    mIsBgmStopped = false;
}

void BunbunAndPunpunTagObjNrvBattle::execute(al::NerveKeeper* a1)
{
    ((BunbunAndPunpunTagObj*)a1->mHost)->updateBattle();
}

void BunbunAndPunpunTagObjNrvStandBy::execute(al::NerveKeeper* a1)
{
    BunbunAndPunpunTagObj* host = (BunbunAndPunpunTagObj*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPuppet)) return;
    rp::startPuppetAction(host->mPuppet, "WaitBattle");
    al::pauseStageBgm(0x2D);
    al::setNerve(host, &sBunbunAndPunpunTagObjNrvDemo);
}

void BunbunAndPunpunTagObjNrvBattleBunbun::execute(al::NerveKeeper* a1)
{
    ((BunbunAndPunpunTagObj*)a1->mHost)->updateBattle();
}

void BunbunAndPunpunTagObjNrvBattlePunpun::execute(al::NerveKeeper* a1)
{
    ((BunbunAndPunpunTagObj*)a1->mHost)->updateBattle();
}
