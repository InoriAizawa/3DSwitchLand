#include "Demo/StartEventBattleShip.hpp"

#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/StartEvent.hpp"
#include "Demo/StartEventBattleShipInfo.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVectorX.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/StartEventBattleShipNrvDemo.hpp"
#include "Library/Nerve/StartEventBattleShipNrvEnd.hpp"
#include "Library/Nerve/StartEventBattleShipNrvStandBy.hpp"
#include "Library/Nerve/StartEventBattleShipNrvWipeClose.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern StartEventBattleShipInfo sStartEventBattleShipInfos[9];

void StartEventBattleShip::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    objectName = "";
    al::tryGetObjectName(&objectName, info);
    const char* objectName2 = objectName;
    s32 infoIndex = 0;
    while (!al::isEqualString(sStartEventBattleShipInfos[infoIndex].mObjectName, objectName2)) {
        infoIndex++;
        if (infoIndex < 9) continue;
    L20:;
        makeActorDead();
        return;
    }
    s32 v4 = infoIndex * 9;
    s32 info_ = (v4 << 2) + (s32)sStartEventBattleShipInfos;
    if ((v4 << 2) + (s32)sStartEventBattleShipInfos == 0) goto L20;
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    if (field<s32>(info_, 0xC) == 1) {
        mWipeUpper = new al::WipeSimple("\215\225\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* 黒フェード(上画面) */, "WipeFadeBlack", *info.mLayoutInitInfo, "Demo");
    }
    mWipeLower = new al::WipeSimple("\215\225\203\164\203\106\201\133\203\150(\211\272\211\346\226\312)" /* 黒フェード(下画面) */, "WipeFadeBlackD", *info.mLayoutInitInfo, "Demo");
    mSoundListenerChanger = new SoundListenerChanger();
    mBgmType = field<s32>(info_, 0x10);
    mStageSeType = field<s32>(info_, 0x14);
    mSoundListenerName = (const char*)field<s32>(info_, 0x18);
    mIsDrawPlayerShadowFirst = field<u8>(info_, 0x1C);
    s32 v13 = field<s32>(info_, 0x20);
    if (v13 != 1) v13 = 0;
    mIsUseFog = v13;
    mDemoObjHolder = rp::createDemoSceneObjHolder((const char*)field<s32>(info_, 0x4), info, -1, NULL, false);
    al::initNerve(this, &sStartEventBattleShipNrvStandBy, 0);
    goto L20;
}

void StartEventBattleShip::appear()
{
    mSoundListenerChanger->start(mSoundListenerName);
    al::setNerve(this, &sStartEventBattleShipNrvStandBy);
    if (!mIsUseFog) al::invalidateFog();
    al::LiveActor::appear();
}

StartEventBattleShip::StartEventBattleShip(const sead::SafeString& a1)
    : StartEvent(a1)
{
    mDemoObjHolder = NULL;
    mWipeUpper = NULL;
    mWipeLower = NULL;
    mSoundListenerChanger = NULL;
    mBgmType = -1;
    mSoundListenerName = NULL;
    mStageSeType = -1;
    mIsDrawPlayerShadowFirst = false;
    mIsUseFog = true;
}

void al::validateFog()
{
    al::getLiveActorKit()->mFogDirector->mIsInvalid = false;
}

bool StartEventBattleShip::isUseCinemaFrame()
{
    return true;
}

bool StartEventBattleShip::isDrawPlayerShadowFirst()
{
    return mIsDrawPlayerShadowFirst;
}

void StartEventBattleShipNrvEnd::execute(al::NerveKeeper* a1)
{
    StartEventBattleShip* host = (StartEventBattleShip*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::WipeSimple* wipeUpper = host->mWipeUpper;
    if (wipeUpper) wipeUpper->startOpen(0xF);
    s32 bgmType = host->mBgmType;
    if (bgmType == 1 || bgmType == 2 || bgmType == 3) rp::startBgm("Stage");
    host->mWipeLower->startOpen(0xF);
    rp::endDemo(host->mDemoObjHolder);
    host->mSoundListenerChanger->end();
    if (host->mStageSeType == 1) rp::setStageSeType(0);
    if (!host->mIsUseFog) al::validateFog();
    host->kill();
}

void StartEventBattleShipNrvDemo::execute(al::NerveKeeper* a1)
{
    StartEventBattleShip* host = (StartEventBattleShip*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mBgmType == 0) al::startStageBgm("Stage");
        host->mDemoObjHolder->startCut(0);
    }
    if (host->mBgmType == 1 && al::isStep(host, 1)) al::startStageBgm("Start");
    if (host->mBgmType == 2 && al::isStep(host, 0x55)) al::startStageBgm("Start");
    if ((!host->mDemoObjHolder->isExistPlayer() || !host->mDemoObjHolder->isPlayerCutEnd()) && (!host->mDemoObjHolder->isExistCamera() || !host->mDemoObjHolder->isCameraEnd(0))) return;
    al::WipeSimple* wipeUpper = host->mWipeUpper;
    if (!wipeUpper) {
        al::stopScene(3);
        al::setNerve(host, &sStartEventBattleShipNrvEnd);
        return;
    }
    wipeUpper->startClose(0xF);
    al::setNerve(host, &sStartEventBattleShipNrvWipeClose);
}

void StartEventBattleShipNrvWipeClose::execute(al::NerveKeeper* a1)
{
    StartEventBattleShip* host = (StartEventBattleShip*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sStartEventBattleShipNrvEnd);
}

void StartEventBattleShipNrvStandBy::execute(al::NerveKeeper* a1)
{
    StartEventBattleShip* host = (StartEventBattleShip*)a1->mHost;
    if (!rp::tryStartDemoWithPuppet(host->mDemoObjHolder)) return;
    host->mWipeLower->startWait();
    if (host->mStageSeType == 1) rp::setStageSeType(2);
    al::setNerve(host, &sStartEventBattleShipNrvDemo);
}
