#include "Boss/KoopaStateDemoBattleStart.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Enemy/GhostPlayerRecorder.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateDemoBattleStartNrvEnd.hpp"
#include "Library/Nerve/KoopaStateDemoBattleStartNrvRoar.hpp"
#include "Library/Nerve/KoopaStateDemoBattleStartNrvStart.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

extern s32 data_003F3388;

void Koopa::startRoarCamera()
{
    al::CameraTicket* roarCamera = mCameras->mRoarCamera;
    if (!roarCamera) return;
    al::startCamera(roarCamera);
}

void GhostPlayerRecorder::stopRecord()
{
    mIsStopRecord = 1;
}

void GhostPlayerRecorder::restartRecord()
{
    mIsStopRecord = 0;
}

void PlayerFigureStatus::changeSilently(const s32& figure)
{
    mNextFigure = (PlayerFigure)*&figure;
    mChangeState = 1;
}

void KoopaStateDemoBattleStart::appear()
{
    rp::stopGhostPlayerRecord(NULL);
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDemoBattleStartNrvStart);
}

KoopaStateDemoBattleStart::KoopaStateDemoBattleStart(Koopa* koopa)
{
    mKoopa = koopa;
    mPuppet = NULL;
    initNerve(&sKoopaStateDemoBattleStartNrvStart, 0);
}

void Koopa::endRoarCamera()
{
    al::CameraTicket* roarCamera = mCameras->mRoarCamera;
    if (roarCamera) al::endCamera(roarCamera);
    al::requestCameraReset();
}

void al::requestCameraReset()
{
    al::getCameraDirector()->mIsRequestReset = true;
}

void rp::changePlayerFigureToStart()
{
    rp::changePlayerFigure(rp::getStartPlayerFigure());
}

void rp::changePlayerFigure(s32 figure)
{
    s32 b10;
    b10 = figure;
    al::LiveActor* playerActor = getPlayerActor();
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerActor, 0x74), 0x40))->changeSilently(b10);
}

void rp::endPuppet(PlayerPuppet** puppet)
{
    ((PlayerHolder*)al::getSceneObj(cSceneObjId_PlayerHolder))->endPuppet();
    if (puppet) *puppet = NULL;
}

void rp::stopGhostPlayerRecord(al::LiveActor* actor)
{
    if (al::isExistSceneObj(cSceneObjId_GhostPlayerRecorder)) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_GhostPlayerRecorder);
        if (iSceneObj) ((GhostPlayerRecorder*)iSceneObj)->stopRecord();
    }
}

void rp::restartGhostPlayerRecord(al::LiveActor* actor)
{
    if (al::isExistSceneObj(cSceneObjId_GhostPlayerRecorder)) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_GhostPlayerRecorder);
        if (iSceneObj) ((GhostPlayerRecorder*)iSceneObj)->restartRecord();
    }
}

bool rp::isPadTriggerAOrB(s32 port)
{
    bool v2;
    if (!al::isPadTriggerA(port)) {
        v2 = al::isPadTriggerB(port);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

bool rp::isOnSessionFlag(const char* flagName)
{
    return getPlaySession()->mFlags->isOn(flagName);
}

void KoopaStateDemoBattleStartNrvEnd::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleStart* host = (KoopaStateDemoBattleStart*)a1->mHost;
    rp::restartGhostPlayerRecord(NULL);
    al::tryStartAction(host->mKoopa, "Wait");
    rp::endPuppet(&host->mPuppet);
    host->mKoopa->endRoarCamera();
    rp::restartTimeLimit();
    host->kill();
}

void KoopaStateDemoBattleStartNrvRoar::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleStart* host = (KoopaStateDemoBattleStart*)a1->mHost;
    s32 v2 = al::isActionEnd(host->mKoopa);
    if (al::isGreaterEqualStep((al::IUseNerve*)host, 0x5A) && (rp::isCurrentCourseCleared() || rp::isOnSessionFlag((const char*)data_003F3388))) v2 |= rp::isPadTriggerAOrB(0);
    if (v2 == 0) return;
    rp::onSessionFlag((const char*)data_003F3388);
    rp::startBgm("Boss");
    al::stopScene(3);
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleStartNrvEnd);
}

void KoopaStateDemoBattleStartNrvStart::execute(al::NerveKeeper* a1)
{
    KoopaStateDemoBattleStart* host = (KoopaStateDemoBattleStart*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPuppet)) return;
    rp::stopTimeLimit();
    al::showModel(host->mKoopa);
    host->mKoopa->startRoarCamera();
    rp::startPuppetAction(host->mPuppet, "WaitBattle");
    al::tryStartAction(host->mKoopa, "DemoRoar");
    al::setNerve((al::LiveActor*)host, &sKoopaStateDemoBattleStartNrvRoar);
    rp::stopBgm(0x1E);
}
