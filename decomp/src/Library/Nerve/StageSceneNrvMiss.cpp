#include "Library/Nerve/StageSceneNrvMiss.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/StageSceneNrvMissEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageScene.hpp"
#include "System/Application.hpp"

void StageSceneNrvMiss::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->kill();
        rp::invalidateStageOperation();
        rp::invalidateGuideView3D();
        al::invalidateCameraWave();
        al::SimpleLayoutAppear* missText = host->mMissText;
        missText->appear();
        al::stopAllBgm(1);
        host->mScreenFade->start(0xF, 0x17, sStageSceneMissColor, 0.8f);
    }
    al::holdSeVolumeSystem("\203\176\203\130" /* ミス */, 2, 0);
    host->updatePlayer(false);
    al::getLiveActorKit()->mFogDirector->mIsStopUpdate = true;
    al::getLiveActorKit()->mClippingDirector->mViewGroupHolder->unk10 = 1;
    if (al::isStep((al::IUseNerve*)host, 0x14)) rp::startMissBgm();
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x28)) return;
    al::setNerve((al::LiveActor*)host, &sStageSceneNrvMissEnd);
}
