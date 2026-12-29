#include "Scene/SceneHeapSetter.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectMenuParts.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/TitleMenu.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflManager.hpp"
#include "Library/Cfl/CflMatrix.hpp"
#include "Library/Cfl/CflMatrixTranslation.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Controller/PadDataFrame.hpp"
#include "Library/Controller/PadDataPlayer.hpp"
#include "Library/Controller/PadReplayWrapper.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvLoad.hpp"
#include "Library/Nerve/TitleMenuNrvBegin.hpp"
#include "Library/Nerve/TitleSceneNrvLoadSaveData.hpp"
#include "Library/Nerve/TitleSceneNrvStreetPassCheck.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/System/SystemKit.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerActorInitInfo.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/TitleScene.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "Scene/TitleSecondLoaderFunctor.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"
#include "Unsorted/sead__ControllerWrapperBase.hpp"

extern s32 data_003AE12C;
extern s32 data_003AE130;
extern u8 data_003B2014[];

void TitleScene::initPlayer(al::Resource* stageResource, const al::ActorInitInfo& info)
{
    s32 marioNo[3];
    al::ByamlIter byamlIter;
    if (al::tryGetPlacementInfo(&byamlIter, stageResource, "StartInfo")) {
        s32 checkpointIndex = rp::getCheckpointIndex();
        s32 startNum = byamlIter.getSize();
        al::ByamlIter playerStartIter;
        s32 i = 0;
        if (startNum > 0) {
            do {
                al::ByamlIter startIter;
                byamlIter.tryGetIterByIndex(&startIter, i);
                field<s32>(marioNo, 0x0) = -1;
                startIter.tryGetIntByKey((s32*)marioNo, "MarioNo");
                s32 v11 = field<s32>(marioNo, 0x0);
                if (v11 == 1 || v11 == 2) {
                    al::tryGetTrans((sead::Vector3f*)((u8*)this + v11 * 12 + 0x54), startIter);
                    s32 v14 = field<s32>(marioNo, 0x0);
                    al::tryGetRotate(&mStartTrans[v14 + 1], startIter);
                }
                i++;
                if (field<s32>(marioNo, 0x0) == checkpointIndex) playerStartIter = startIter;
            } while (i < startNum);
        }
        al::ActorInitInfo actorInitInfo;
        al::initActorInitInfo(&actorInitInfo, &playerStartIter, info);
        void* player = operator new(0x15C);
        void* p2 = player;
        if (p2) {
            new (p2) PlayerActor(mCameraDirector->mBaseLookAtCamera);
            player = p2;
        }
        mPlayer = (PlayerActor*)player;
        PlayerActorInitInfo playerActorInitInfo;
        vcall<void>(player, 0x60, (s32)&actorInitInfo, (s32)&playerActorInitInfo);
        setPlayerActor(mPlayer);
        rp::changePlayerFigure(0);
    }
}

void TitleSceneNrvStreetPassCheck::execute(al::NerveKeeper* a1)
{
    ((TitleScene*)a1->mHost)->exeStreetPass();
}

void TitleScene::init()
{
    al::initRandomSeed(0);
    initAndLoadStageResource("TitleStage", 1, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();

    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter placementInfo;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, placementInfo, &layoutInitInfo, mLiveActorKit);

    mWipe = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", layoutInitInfo, 0);
    initSound("TitleStage", 0, (al::SoundListenerTarget*)&sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "TitleScene", 4);
    al::createSceneObj(cSceneObjId_TimerSePlayer);
    rp::createCameraShaker(mCameraDirector->mProjection);

    ItemDirector* itemDirector = new ItemDirector(false, false, 2);
    itemDirector->initCoinCharger(layoutInitInfo);
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);
    al::setSceneObj((al::ISceneObj*)new CommonLayoutHolder(), cSceneObjId_CommonLayoutHolder);

    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), 1);
    initLight(mStageResourceKeeper->getResourceDesign(), 1);
    initPlayer(mStageResourceKeeper->getResourceMap(), actorInitInfo);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);
    mPlayerHolder->setPlayer(mPlayer);
    initCamera(mStageResourceKeeper->getResourceMap());

    al::createPadReplayWrapper(0);
    mPadDataPlayer = new al::PadDataPlayer();
    mTitleLogo = new TitleLogo(layoutInitInfo);
    mTitleLogo->kill();
    mTitleMenu = new TitleMenu(layoutInitInfo);
    mTitleMenu->kill();
    mStateStreetPass = new TitleSceneStateStreetPass(this, layoutInitInfo);
    mStateStreetPass->init();
    mStateStreetPass->kill();
    mFileSelectMenu = new FileSelectMenu(&layoutInitInfo);
    mFileSelectMenu->kill();

    endInit(actorInitInfo);
    mLiveActorKit->endInit();
    initNerve(&sTitleSceneNrvLoadSaveData, 0);
}

void TitleScene::appear()
{
    al::Scene::appear();
    al::setNerve((al::LiveActor*)this, &sTitleSceneNrvLoadSaveData);
    TitleLogo* titleLogo = mTitleLogo;
    if (!titleLogo->mIsAlive) titleLogo->startBegin();
    TitleMenu* titleMenu = mTitleMenu;
    if (titleMenu->mIsAlive) return;
    titleMenu->appearBegin();
}

void TitleScene::control()
{
    if (!mIsActive3D) {
        al::updateKitList(mLiveActorKit, "\202\121\202\143" /* ２Ｄ */);
        al::updateKitList(mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（ベース２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\202\121\202\143\201\152" /* エフェクト（２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（下画面ベース２Ｄ） */);
        al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\202\121\202\143\201\152" /* エフェクト（下画面２Ｄ） */);
        mLayoutKit->update();
    } else {
        mCameraDirector->update();
        al::finishCameraUpdate();
        al::getSceneAudio()->update_001D58E0();
        mLiveActorKit->execute();
        mLayoutKit->update();
    }
    if (mIsSecondLoading) {
        mSecondLoader->update();
        if (mSecondLoader->isEnd()) {
            mTitleMenu->setLoadEnd();
            mIsSecondLoading = false;
        }
    }
    rp::getCommonLayoutHolder()->updateAreas();
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_TimerSePlayer);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x4);
    ((TimerSePlayer*)(void*)iSceneObj)->update();
    if (mIsRequestChange3D) {
        bool isRequestActive3D = mIsRequestActive3D;
        bool isRequestChangePadReplay = mIsRequestChangePadReplay;
        mIsActive3D = isRequestActive3D;
        if (isRequestChangePadReplay) {
            if (!isRequestActive3D) {
                al::pausePadReplay(0);
            } else {
                al::startPadReplay(0);
            }
        }
        mIsRequestChange3D = false;
        mIsRequestActive3D = false;
        mIsRequestChangePadReplay = false;
    }
    al::Se* bgm = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE");
    al::Se* se2 = al::tryFindPlayingSe(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE_HEAD");
    if (!nn::snd::getHeadphoneStatus()) {
        if (bgm) al::setSeVolume((al::SoundVolumeControl*)bgm, 1.0f);
        if (se2) al::setSeVolume((al::SoundVolumeControl*)se2, 0.0f);
    } else {
        if (bgm) al::setSeVolume((al::SoundVolumeControl*)bgm, 0.0f);
        if (se2) al::setSeVolume((al::SoundVolumeControl*)se2, 1.0f);
    }
}

void TitleScene::drawMain()
{
    sead::StereoCamera* stereoCamera = mCameraDirector->mStereoCamera;
    if (!mIsActive3D) {
        mLiveActorKit->mModelRenderer->startRecord(&stereoCamera->mLeftCamera, &stereoCamera->mLeftProjection);
        nngxUpdateState(0x3FFF);
    } else {
        drawModel(&stereoCamera->mLeftCamera, &stereoCamera->mLeftProjection, true);
    }
    drawTopScreenLayout(true);
    rp::setLayoutProjection(mLayoutKit, 1, 0);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    al::drawKit(mLiveActorKit, (const char*)data_003B2014);
}

void TitleScene::drawSub()
{
    sead::StereoCamera* stereoCamera = mCameraDirector->mStereoCamera;
    if (!mIsActive3D) {
        nngxUpdateState(0x3FFF);
    } else {
        drawModel(&stereoCamera->mRightCamera, &stereoCamera->mRightProjection, false);
    }
    drawTopScreenLayout(false);
    rp::setLayoutProjection(mLayoutKit, 0, 0);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    al::drawKit(mLiveActorKit, (const char*)data_003B2014);
}

TitleScene::TitleScene(WipeHolder* wipeHolder)
{
    mWipeHolder = wipeHolder;
    mTitleLogo = NULL;
    mTitleMenu = NULL;
    mStateStreetPass = NULL;
    mFileSelectMenu = NULL;
    mPlayer = NULL;
    mPlayerPuppet = NULL;
    mPlayerHolder = NULL;
    mNoInputStep = 0;
    mPadDataPlayer = NULL;
    mIsDemoEnd = false;
    mIsActive3D = false;
    mIsRequestChange3D = false;
    mIsRequestActive3D = false;
    mIsRequestChangePadReplay = false;
    mIsAppearedTitleMenu = false;
    mSecondLoader = new TitleSecondLoader();
}

TitleScene::~TitleScene()
{
    FileSelectMenu* fileSelectMenu = mFileSelectMenu;
    if (fileSelectMenu) vcall<void>(fileSelectMenu, 0x24, (s32)fileSelectMenu);
    TitleSecondLoader* secondLoader = mSecondLoader;
    if (secondLoader) {
        secondLoader->~TitleSecondLoader();
        operator delete(secondLoader);
    }
    al::endPadReplay(0);
    rp::finalizeMiiSystem();
}

void TitleMenu::appearBegin()
{
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "InOut", "Begin", 0);
    al::setNerve((al::LiveActor*)this, &sTitleMenuNrvBegin);
}

void TitleMenu::setLoadEnd()
{
    mIsLoadEnd = true;
}

void TitleSecondLoader::threadFunction()
{
    sead::Heap* heap2;
    u8 step = mStep;
    s32 oldHeap = 1;
    if (step == 1) {
        sead::Heap* heap = al::getStationed2ndHeap();
        if (heap) oldHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        alProjectInterface::getSystemKit()->createMiiSystem();
        alProjectInterface::getSystemKit()->initMiiSystem();
        heap2 = (sead::Heap*)oldHeap;
        if (oldHeap == 1) goto L4F;
    } else {
        if (step != 2) {
            if (step != 3) goto L4F;
            al::SceneHeapSetter sceneHeapSetter;
            rp::createMiiParts();
            al::MiiSystem* miiSystem = getMiiSystem();
            MiiIconDrawer* iconDrawer = miiSystem->mIconDrawer;
            if (iconDrawer) iconDrawer->allocDepthBuffer(64, 64);
            sead::Heap* prevHeap = sceneHeapSetter.mPrevHeap;
            if ((u32)(s32)prevHeap == (u32)1) goto L4F;
            sHeapMgr->setCurrentHeap(prevHeap);
            goto L4F;
        }
        sead::Heap* heap3 = al::getStationed2ndHeap();
        if (heap3) oldHeap = (s32)sHeapMgr->setCurrentHeap(heap3);
        al::loadResourceCategory("\221\346\223\361\217\355\222\223" /* 第二常駐 */);
        heap2 = (sead::Heap*)oldHeap;
        if (oldHeap == 1) goto L4F;
    }
    sHeapMgr->setCurrentHeap(heap2);
L4F:;
    mIsRunning = false;
}

void TitleSecondLoader::update()
{
    u8 step = mStep;
    if (step != 4 && !mIsRunning) {
        s32 nextStep = (u8)(step + 1);
        mStep = nextStep;
        if (nextStep != 4) {
            mIsRunning = true;
            mThread->start();
        }
    }
}

bool TitleSecondLoader::isEnd()
{
    return mStep == 4 ? 1 : 0;
}

TitleSecondLoader::TitleSecondLoader()
{
    al::FunctorBase functorBase;
    mStep = 0;
    mIsRunning = false;
    void* p = operator new(16);
    if (!p) {
        mThread = (al::AsyncFunctorThread*)p;
    } else {
        s32 v2 = data_003AE130;
        functorBase.mFunction = data_003AE12C;
        functorBase.mFunctionAdjustment = v2;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5BEC;
        functorBase.mObject = this;
        new (p) al::AsyncFunctorThread("\203\136\203\103\203\147\203\213\221\346\202\121\203\215\201\133\203\150\203\130\203\214\203\142\203\150" /* タイトル第２ロードスレッド */, functorBase, sTitleSecondLoaderThreadPriorities[4]);
        mThread = (al::AsyncFunctorThread*)p;
    }
    if (alProjectInterface::getSystemKit()->isInitializedMiiSystem()) mStep = 2;
}

TitleSecondLoader::~TitleSecondLoader()
{
    al::AsyncFunctorThread* thread = mThread;
    if (thread) {
        delete thread;
        mThread = NULL;
    }
}

GameDataFile* rp::getLastSavedFile()
{
    s32 fileIndex = rp::findLastSavedFileIndex();
    if (fileIndex < 0) return NULL;
    return getGameDataHolder()->getFile(fileIndex);
}

void rp::startLoadSaveData()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    SaveDataAccessSequence* saveAccessor = gameDataHolder->mSaveDataAccessSequence;
    nn::applet::disableSleep(false);
    saveAccessor->mIsShowCompleted = false;
    saveAccessor->mIsUseLowerWindow = true;
    al::setNerve((al::LiveActor*)saveAccessor, &sSaveDataAccessSequenceNrvLoad);
}

void al::loadResourceCategory(const sead::SafeString& category)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mResourceSystem->loadCategory(category);
}

void al::PadDataPlayer::load(const char* name)
{
    s32 nextButtons;
    mIndex = 0;
    al::Resource* resource = al::findOrCreateResource("ObjectData/PadData");
    sead::FixedSafeString<256> string;
    string.format("%s.bin", name);
    void* file = resource->getFile(string);
    mFrames = (al::PadDataFrame*)file;
    if (field<s32>(file, mIndex * 16) == -1) mIsEnd = true;
    void* frame = file;
    if (field<s32>(file, 0x0) != -1) {
        do {
            nextButtons = field<s32>(frame, 0x10);
            frame = (u8*)frame + 0x10;
        } while (nextButtons != -1);
    }
    mFrameNum = (s32)((u8*)frame + -(s32)file) >> 4;
}

void al::pausePadReplay(s32 port)
{
    al::getPadReplayWrapper(port)->mIsPlaying = false;
}

void al::startPadReplay(s32 port)
{
    al::getPadReplayWrapper(port)->mIsPlaying = true;
}

void al::setPadReplay(al::PadDataPlayer* player, s32 port)
{
    al::getPadReplayWrapper(port)->mPlayer = player;
}

void al::createPadReplayWrapper(s32 port)
{
    void* p = operator new(0x180);
    if (!p) return;
    sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
    new (p) al::PadReplayWrapper(sControllerMgr2->mControllers.at(port));
}

void al::MiiSystem::initialize()
{
    u8 v = field<u8>(this, 0x5);
    mIsInitializing = true;
    cfl::loadResource(mResource);
    CflResult result = cfl::initialize(mWorkBuffer, mResource, mResourceSize, v != 0 ? 1 : 0);
    if (result != cCflResult_Success) {
        if (result != cCflResult_Recreated) return;
        mIsDatabaseRecreated = true;
    }
    bool isInit = cfl::isInitialized();
    if (isInit != 1) {
        mIsInitializing = false;
    } else {
        cfl::setSpecialMiiPassword(0x13DE28CF);
        mIsInitializing = false;
        mIsInitialized = true;
    }
}

al::MiiSystem::MiiSystem()
{
    mIsInitializing = false;
    mIsInitialized = false;
    mIsPartsCreated = false;
    mIsDatabaseRecreated = false;
    field<u8>(this, 0x4) = 0;
    field<u8>(this, 0x5) = 0;
    mResourceSize = 0;
    mResource = NULL;
    mWorkBuffer = NULL;
    mIconDrawer = NULL;
    mHiddenMiiReader = NULL;
    mTextureHolder = NULL;
    nn::ubl::initialize();
    s32 v3 = field<u8>(this, 0x5) != 0 ? 1 : 0;
    s32 resourceSize = cfl::getResourceSize();
    mResourceSize = resourceSize;
    mResource = sead::allocFromCurrentHeap(resourceSize, 4);
    mWorkBuffer = sead::allocFromCurrentHeap(cfl::getWorkSize(v3), 4);
    field<s32>(this, 0x14) = (s32)sead::allocFromCurrentHeap(0x400, 4);
}

void al::SystemKit::createMiiSystem()
{
    mMiiSystem = new al::MiiSystem();
}

void al::SystemKit::destroyMiiSystem()
{
    al::MiiSystem* miiSystem = mMiiSystem;
    if (miiSystem) {
        miiSystem->destroy();
        mMiiSystem = NULL;
    }
}

void al::createMiiParts()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::MiiSystem* miiSystem = systemKit->mMiiSystem;
    if (!miiSystem) return;
    miiSystem->createParts();
}

void al::SystemKit::initMiiSystem()
{
    al::MiiSystem* miiSystem = mMiiSystem;
    if (miiSystem->mIsInitialized) return;
    miiSystem->initialize();
}

bool al::SystemKit::isInitializedMiiSystem()
{
    al::MiiSystem* miiSystem = mMiiSystem;
    if (miiSystem) miiSystem = (al::MiiSystem*)miiSystem->mIsInitialized;
    return (s32)miiSystem;
}

void MiiIconDrawer::allocDepthBuffer(s32 width, s32 height)
{
    void* p = (void*)(width * height);
    if (!mDepthBuffer) {
        mPixelNum = (s32)p;
        p = sead::allocFromCurrentHeap((s32)p << 2, 128);
        mDepthBuffer = p;
    }
}

al::SceneHeapSetter::SceneHeapSetter()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    sead::Heap* sceneHeap = systemKit->mMemorySystem->mSceneHeap;
    mPrevHeap = NULL;
    if (!sceneHeap) {
        mPrevHeap = (sead::Heap*)1;
    } else {
        mPrevHeap = sHeapMgr->setCurrentHeap(sceneHeap);
    }
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    mHeap = systemKit2->mMemorySystem->mSceneHeap;
}

void TitleScene::drawBottom()
{
    drawBottomScreenBaseLayout();
    drawBottomScreenLayout();
}

void TitleSceneNrvLoadSaveData::execute(al::NerveKeeper* a1)
{
    s32 courseId[2];
    const char* replayName;
    TitleScene* host = (TitleScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::startLoadSaveData();
    if (!rp::updateSaveDataAccess()) return;
    host->mIsSecondLoading = true;
    al::setNerve((al::LiveActor*)host, &sTitleSceneNrvStreetPassCheck);
    GameDataFile* gameDataFile = rp::getLastSavedFile();
    if (gameDataFile) {
        new (courseId) CourseId(gameDataFile->mCourseIndex);
        if (((CourseId*)courseId)->isSpecialWorld()) {
            replayName = "TitleStage2";
            goto L1A;
        }
    }
    replayName = "TitleStage1";
L1A:;
    host->mPadDataPlayer->load(replayName);
    al::setPadReplay(host->mPadDataPlayer, 0);
}
