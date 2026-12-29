#include "Library/Nerve/StageSceneNrvTimeUp.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/StageSceneNrvMiss.hpp"
#include "Library/Nerve/StageSceneNrvMissEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerWallActionCheck.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageScene.hpp"
#include "System/Application.hpp"

void StageSceneNrvTimeUp::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::invalidateStageOperation();
        rp::invalidateGuideView3D();
        al::invalidateCameraWave();
        al::SimpleLayoutAppear* timeUpText = host->mTimeUpText;
        timeUpText->appear();
        rp::killPlayer();
        al::stopAllBgm(1);
        host->mScreenFade->start(0xF, 0x17, sStageSceneMissColor, 0.8f);
    }
    al::holdSeVolumeSystem("\203\136\203\103\203\200\203\101\203\142\203\166" /* タイムアップ */, 2, 0);
    host->updatePlayer(false);
    if (al::isStep((al::IUseNerve*)host, 0x14)) rp::startMissBgm();
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x28)) return;
    al::setNerve((al::LiveActor*)host, &sStageSceneNrvMissEnd);
}
