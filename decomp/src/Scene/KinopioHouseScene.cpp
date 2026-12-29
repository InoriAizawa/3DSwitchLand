#include "Scene/KinopioHouseSceneParts.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/BottomScreenCamera.hpp"
#include "Camera/BottomScreenCameraParam.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/ItemStockDirectorPatapataWing.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/PauseMenu.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvFirstAlbumMessage.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvFirstPresentMessage.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvGameOverHint.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvGameOverStart.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GoalDoor.hpp"
#include "MapObj/PhotoAlbum.hpp"
#include "MapObj/RestartObj.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerActorInitInfo.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/IUseGoal.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern const char* sFirstPresentFlagName;
extern const char* sFirstAlbumFlagName;

void KinopioHouseSceneNrvGameOverHint::execute(al::NerveKeeper* a1)
{
    s32 b18[6];
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        sead::FormatFixedSafeString<64> prefix("KinopioGameOver");
        sead::FormatFixedSafeString<64> suffix("Stage");
        ProductStageStartParam* startParam = host->mStartParam;
        const char* stageName_ = startParam->getStageName();
        s32 v2 = prefix.calcLength();
        sead::FormatFixedSafeString<32> hintName;
        hintName.formatV(&stageName_[v2], args_at(b18));
        s32 v5 = suffix.calcLength();
        hintName.chop(v5);
        rp::startMessageWindow("GameOverHint", hintName.cstr(), false);
        if (host->mGuidePlay) {
            const char* p2 = hintName.cstr();
            al::MessageHolder* messageHolder = rp::getSystemMessage("GameOverPlayGuide");
            rp::setPaneSystemMessage(host->mGuidePlay, "TxtGuide", messageHolder, p2);
        }
        rp::invalidateGuideView3D();
    }
    host->updatePlay();
    if (rp::isMessageWindowAlive()) return;
    al::SimpleLayoutAppearWait* guidePlay = host->mGuidePlay;
    if (guidePlay) guidePlay->appear();
    rp::validateSceneInput();
    host->mPlayerHolder->endPuppet();
    rp::changeBgmVolume(0, 0x14);
    rp::validateGuideView3D();
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvWait);
}

void KinopioHouseScene::requestStopPlay(s32 frameNum)
{
    if (!mIsRequestedPlayStop) {
        mPlayStopFrame = frameNum;
        mPlayStopDelay = 1;
        mIsRequestedPlayStop = true;
    }
}

void KinopioHouseScene::initGoal(al::Resource* resource, const al::ActorInitInfo& info)
{
    const char* objectName;
    al::ByamlIter goalInfoIter;
    bool v2 = al::tryGetPlacementInfo(&goalInfoIter, resource, "GoalObjInfo");
    if (v2) {
        s32 size = goalInfoIter.getSize();
        for (s32 i = 0; i < size; i++) {
            al::ByamlIter byamlIter;
            bool v5 = goalInfoIter.tryGetIterByIndex(&byamlIter, i);
            if (v5) {
                al::ActorInitInfo actorInitInfo;
                al::initActorInitInfo(&actorInitInfo, &byamlIter, info);
                objectName = NULL;
                bool v10 = al::tryGetObjectName(&objectName, byamlIter);
                if (v10) {
                    bool v12 = al::isEqualString("PhotoAlbum", objectName);
                    if (!v12) {
                        bool v14 = al::isEqualString("GoalDoor", objectName);
                        if (v14) {
                            GoalDoor* goalDoor_ = new GoalDoor("\203\123\201\133\203\213\203\150\203\101" /* ゴールドア */);
                            vcall<void>(goalDoor_, 0x4, (s32)&actorInitInfo);
                            mGoalDoor = goalDoor_ ? (IUseGoal*)((u8*)goalDoor_ + 0x60) : NULL;
                        }
                    } else if (!mPhotoAlbum) {
                        PhotoAlbum* photoAlbum_ = new PhotoAlbum("\216\312\220\136\203\101\203\213\203\157\203\200" /* 写真アルバム */);
                        vcall<void>(photoAlbum_, 0x4, (s32)&actorInitInfo);
                        mPhotoAlbum = photoAlbum_;
                    }
                }
            }
        }
    }
}

void KinopioHouseSceneNrvFirstAlbumMessage::execute(al::NerveKeeper* a1)
{
    ((KinopioHouseScene*)a1->mHost)->exeFirstMessage();
}

void KinopioHouseScene::exeFirstMessage()
{
    const char* p;
    const char* sFirstPresentFlagName2;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        rp::changeBgmVolume(2, 0x14);
        al::startSeVolume("\203\201\203\142\203\132\201\133\203\127" /* メッセージ */, 0x14);
        rp::startPuppetAction(mPlayerHolder->tryStartPuppet(), "Wait");
        if (al::isNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvFirstPresentMessage)) {
            p = "KinopioHouse_Present";
        } else {
            p = "KinopioHouse_Album";
        }
        rp::startMessageWindow("KinopioHouse", p, false);
        rp::invalidateStageOperation();
        rp::invalidateGuideView3D();
    }
    updatePlay();
    if (rp::isMessageWindowAlive()) return;
    rp::changeBgmVolume(0, 0x14);
    al::startSeVolume("\222\312\217\355" /* 通常 */, 0x14);
    if (al::isNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvFirstPresentMessage)) {
        sFirstPresentFlagName2 = sFirstPresentFlagName;
    } else {
        sFirstPresentFlagName2 = sFirstAlbumFlagName;
    }
    rp::onGameDataFlag(sFirstPresentFlagName2);
    rp::validateSceneInput();
    rp::validateGuideView3D();
    mPlayerHolder->endPuppet();
    al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvWait);
}

void KinopioHouseScene::init()
{
    rp::createMiiParts();
    setCurrentScene();
    const char* stageName = mStartParam->getStageName();
    s32 scenario = mStartParam->getScenario();
    initAndLoadStageResource(stageName, scenario, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();

    BottomScreenCameraParam cameraParam;
    cameraParam.mTarget.x = -52.0f;
    cameraParam.mTarget.y = 78.0f;
    cameraParam.mTarget.z = 0.0f;
    cameraParam.mDistance = 1800.0f;
    cameraParam.mPitchDegree = 5.0f;
    cameraParam.mYawDegree = 0.0f;
    cameraParam.mFovyDegree = 10.0f;
    mBottomScreenCamera = new BottomScreenCamera("\211\272\211\346\226\312\202\122\202\143\203\112\203\201\203\211" /* 下画面３Ｄカメラ */, cameraParam, al::getTopScreenAspect());
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();

    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter placementInfo;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, placementInfo, &layoutInitInfo, mLiveActorKit);

    mScreenFade = new ScreenColorFade();
    initSound(stageName, scenario, (al::SoundListenerTarget*)&sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "KinopioHouseScene", 4);
    rp::createCameraShaker(mCameraDirector->mProjection);

    ItemDirector* itemDirector = new ItemDirector(false, false, 2);
    itemDirector->initCoinCharger(layoutInitInfo);
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    CourseId courseId;
    al::setSceneObj((al::ISceneObj*)new CounterHolder(&layoutInitInfo, *CourseId::fromStartParam(&courseId, mStartParam)), cSceneObjId_CounterHolder);
    if (!al::isEqualString(mStartParam->getStageName(), "KinopioHouseAlbumStage")) {
        const char* gameOver = "KinopioGameOver*";
        if (!sead::isMatchPattern(stageName, &gameOver)) mPresentMessage = new KinopioHousePresentMessage(layoutInitInfo);
    }
    rp::killCounterCollectCoin();
    const char* gameOver = "KinopioGameOver*";
    if (sead::isMatchPattern(stageName, &gameOver)) rp::killCounterWorld();
    al::setSceneObj((al::ISceneObj*)new CommonLayoutHolder(), cSceneObjId_CommonLayoutHolder);
    rp::useMessageWindow();
    rp::useGuideView3D();
    mItemStockDirector = static_cast<ItemStockDirector*>(al::createSceneObj(cSceneObjId_ItemStockDirector));
    mItemStockDirector->init(actorInitInfo, layoutInitInfo);
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);

    mPauseMenu = new PauseMenu("\203\174\201\133\203\131\203\201\203\152\203\205\201\133" /* ポーズメニュー */, layoutInitInfo);
    mPauseMenu->setKinopioHouse();
    const char* gameOverRevival = "KinopioGameOver*";
    if (sead::isMatchPattern(stageName, &gameOverRevival) && !al::isEqualString(stageName, "KinopioGameOverRevivalStage")) {
        mGuidePlay = new al::SimpleLayoutAppearWait("\221\200\215\354\203\113\203\103\203\150" /* 操作ガイド */, "GuidePlay", layoutInitInfo);
        mGuidePlay->kill();
    }

    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), scenario);
    initLight(mStageResourceKeeper->getResourceDesign(), scenario);

    al::Resource* mapResource = mStageResourceKeeper->getResourceMap();
    al::ByamlIter startInfoIter;
    if (al::tryGetPlacementInfo(&startInfoIter, mapResource, "StartInfo")) {
        s32 checkpointIndex = rp::getCheckpointIndex();
        s32 startNum = startInfoIter.getSize();
        al::ByamlIter playerStartIter;
        for (s32 i = 0; i < startNum; i++) {
            al::ByamlIter startIter;
            startInfoIter.tryGetIterByIndex(&startIter, i);
            s32 marioNo = -1;
            startIter.tryGetIntByKey(&marioNo, "MarioNo");
            if (marioNo == checkpointIndex) playerStartIter = startIter;
        }

        al::ActorInitInfo playerInitInfo;
        al::initActorInitInfo(&playerInitInfo, &playerStartIter, actorInitInfo);
        mPlayerActor = new PlayerActor(mCameraDirector->mBaseLookAtCamera);
        mPlayerActor->initPlayer(playerInitInfo, PlayerActorInitInfo());
        setPlayerActor(mPlayerActor);
        rp::changePlayerFigureToStart();
    }

    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    initGoal(mStageResourceKeeper->getResourceMap(), actorInitInfo);
    mPlayerHolder->setPlayer(mPlayerActor);
    initCamera(mStageResourceKeeper->getResourceMap());
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);

    endInit(actorInitInfo);
    mLiveActorKit->endInit();
    initNerve(&sKinopioHouseSceneNrvWait, 0);
}

void KinopioHouseScene::appear()
{
    const char* b18;
    al::Scene::appear();
    al::startStageBgm("Stage");
    rp::invalidateItemStockPatapataWing();
    ProductStageStartParam* startParam = mStartParam;
    const char* stageName = startParam->getStageName();
    b18 = "KinopioGameOver*";
    if (sead::isMatchPattern(stageName, &b18)) {
        rp::killCounterCoin();
        al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvGameOverStart);
        return;
    }
    ProductStageStartParam* startParam2 = mStartParam;
    const char* stageName7 = startParam2->getStageName();
    if ((al::isEqualString(stageName7, "KinopioHouseItemPresentStage") || al::isEqualString(stageName7, "KinopioHouseItemPresentSpStage")) && !isGameDataFlagOn(sFirstPresentFlagName)) {
        al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvFirstPresentMessage);
        return;
    }
    ProductStageStartParam* startParam3 = mStartParam;
    if (!al::isEqualString(startParam3->getStageName(), "KinopioHouseAlbumStage") || isGameDataFlagOn(sFirstAlbumFlagName)) return;
    al::setNerve((al::LiveActor*)this, &sKinopioHouseSceneNrvFirstAlbumMessage);
}

void KinopioHouseScene::drawBottom()
{
    drawBottomScreenBaseLayout();
    if (rp::getStockItem() != cStockItem_None) {
        al::getLiveActorKit()->mFogDirector->mIsSuspended = true;
        mItemStockDirector->drawBottom(&mBottomScreenCamera->mCamera->mMatrix);
        sGraphics->lockDrawContext();
        sead::LookAtCamera** p = &mBottomScreenCamera->mCamera;
        mLiveActorKit->mModelRenderer->startDraw(*p, (sead::Projection*)p[1]);
        al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116\201\152" /* ３Ｄ（アイテムストック） */);
        nngxUpdateState(0x3FFF);
        sGraphics->unlockDrawContext();
        mLayoutKit->endInit();
        al::getLiveActorKit()->mFogDirector->mIsSuspended = false;
    }
    drawBottomScreenLayout();
}

void KinopioHouseSceneNrvWait::execute(al::NerveKeeper* a1)
{
    ((KinopioHouseScene*)a1->mHost)->exeWait();
}

KinopioHouseScene::KinopioHouseScene(ProductStageStartParam* startParam)
{
    mPlayerActor = NULL;
    mStartParam = startParam;
    mBottomScreenCamera = NULL;
    mPlayerHolder = NULL;
    mPauseMenu = NULL;
    mItemStockDirector = NULL;
    mScreenFade = NULL;
    mPlayStopFrame = 0;
    mPlayStopDelay = 0;
    mIsRequestedPlayStop = false;
    mGuidePlay = NULL;
    mPresentMessage = NULL;
    mPhotoAlbum = NULL;
    mGoalDoor = NULL;
}

KinopioHouseScene::~KinopioHouseScene()
{
    rp::finalizeMiiSystem();
}

void ItemStockDirector::init(const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo)
{
    rp::registerItemKinokoSuper((al::LiveActor*)this, "\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */, info);
    rp::registerItemFireFlower((al::LiveActor*)this, "\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */, info);
    rp::registerItemSuperLeaf((al::LiveActor*)this, "\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */, info);
    rp::registerItemBoomerangFlower((al::LiveActor*)this, "\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */, info);
    rp::useMessageWindow();
    void* p = new ButtonItemStock(layoutInfo, info);
    mButton = (ButtonItemStock*)p;
    if (p) p = (u8*)p + 0x8;
    al::setEffectFollowPosPtr((al::IUseEffectKeeper*)p, "Blur", &mStockTrans);
    mCoinCharger = new CoinCharger(layoutInfo);
    mWipeUpper = new al::WipeSimple("\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* フェード(上画面) */, "WipeDark", layoutInfo, "Demo");
    mWipeLower = new al::WipeSimple("\203\164\203\106\201\133\203\150(\211\272\211\346\226\312)" /* フェード(下画面) */, "WipeDark", layoutInfo, "DemoBottom");
}

void KinopioHouseScene::control()
{
    mScreenFade->update();
}

ScreenColorFade::ScreenColorFade()
{
    mDelayFrameNum = 0;
    mFrame = -1;
    mFadeFrameNum = 0;
    mAlphaMax = 0.0f;
    f32 g = sColorBlack.g;
    f32 b = sColorBlack.b;
    f32 a = sColorBlack.a;
    mColor.r = sColorBlack.r;
    mColor.g = g;
    mColor.b = b;
    mColor.a = a;
}

void KinopioHouseScene::drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    drawModel(camera, projection, isLeftEye);
    drawTopScreenLayout(isLeftEye);
}

void rp::registerItemSuperLeaf(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeaf(actor, actorName, info);
}

void rp::killCounterWorld()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterHolder);
    s32 v2 = field<s32>(iSceneObj, 0x18);
    vcall<void>(v2, 0x8);
}

void rp::registerItemFireFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerFireFlower(actor, actorName, info);
}

void rp::registerItemKinokoSuper(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName, info);
}

void PauseMenu::setKinopioHouse()
{
    mIsDisableCourseSelect = true;
    mIsDisableTitle = true;
}

void rp::useGuideView3D()
{
    rp::getCommonLayoutHolder()->mIsUseGuideView3D = true;
}

void rp::killCounterCoin()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterHolder);
    field<u8>(iSceneObj, 0x20) = 1;
    s32 v2 = field<s32>(iSceneObj, 0x8);
    vcall<void>(v2, 0x8);
}

void rp::registerItemBoomerangFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerBoomerangFlower(actor, actorName, info);
}

void rp::killCounterCollectCoin()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterHolder);
    s32 v2 = field<s32>(iSceneObj, 0x10);
    vcall<void>(v2, 0x8);
}

void KinopioHouseSceneNrvGameOverStart::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::invalidateStageOperation();
        rp::startPuppetAction(host->mPlayerHolder->tryStartPuppet(), "Wait");
    }
    host->updatePlay();
    if (!al::isStep((al::IUseNerve*)host, 0x1E)) return;
    rp::changeBgmVolume(2, 0x14);
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvGameOverHint);
}

void KinopioHouseSceneNrvFirstPresentMessage::execute(al::NerveKeeper* a1)
{
    ((KinopioHouseScene*)a1->mHost)->exeFirstMessage();
}
