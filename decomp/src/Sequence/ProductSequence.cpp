#include "Sequence/ProductSequence.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Layout/TitleLogo.hpp"
#include "Layout/WindowSave.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Controller/PadReplayInput.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductSequenceNrvCourseSelect.hpp"
#include "Library/Nerve/ProductSequenceNrvEnding.hpp"
#include "Library/Nerve/ProductSequenceNrvGameOverRoom.hpp"
#include "Library/Nerve/ProductSequenceNrvKinopioHouse.hpp"
#include "Library/Nerve/ProductSequenceNrvLoadPlayer.hpp"
#include "Library/Nerve/ProductSequenceNrvMysteryBox.hpp"
#include "Library/Nerve/ProductSequenceNrvOpening.hpp"
#include "Library/Nerve/ProductSequenceNrvSave.hpp"
#include "Library/Nerve/ProductSequenceNrvSoftReset.hpp"
#include "Library/Nerve/ProductSequenceNrvStage.hpp"
#include "Library/Nerve/ProductSequenceNrvTitle.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvEndToTitle.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadDemo.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadMiss.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadStageClear.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlay.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlayDemo.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlayWorldDemo.hpp"
#include "Library/Nerve/ProductStateEndingNrvPlayEndRoll.hpp"
#include "Library/Nerve/ProductStateEndingNrvPlayLetter.hpp"
#include "Library/Nerve/ProductStateEndingNrvSave.hpp"
#include "Library/Nerve/ProductStateKinopioGameOverNrvPlay.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvPlay.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvPlayPhotoAlbum.hpp"
#include "Library/Nerve/ProductStateTitleNrvLoad.hpp"
#include "Library/Nerve/ProductStateTitleNrvLoadFirst.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSaveCompleted.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/MaterialTextureCoordinator.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Screen/ScreenCapture.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/DirectTextureCtr.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/MethodType.hpp"
#include "Library/Sead/OrthoCameraTypes.hpp"
#include "Library/Sead/OrthoProjectionTypes.hpp"
#include "Library/Sead/PrimitiveRenderer.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/PrimitiveRendererTexturedQuad.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sequence/SequenceTypes.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileWrite.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "Save/SaveDataAccessSequenceStartSave.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/CourseSelectReturnType.hpp"
#include "Sequence/ProductSequenceFunctor.hpp"
#include "Sequence/ProductSequenceMysteryBox.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateEnding.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateKinopioGameOver.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllConfirmFirst.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllConfirmSecond.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllFormat.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllResult.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllWait.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "Sequence/ProductStateTitleNrvWipeOpen.hpp"
#include "Sequence/ProductStateTitleNrvWipeOpenFirst.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "Sound/PlayerVoiceMario.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/PhotoWriterFunction.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003A8E20;
extern s32 data_003A8E24;
extern u8 data_003A8E28[];

void rp::createSaveDataAccessSequence(const al::LayoutInitInfo& info)
{
    getGameDataHolder()->createSaveDataAccessSequence(info);
}

bool TitleScene::isEndSecondLoad()
{
    return mSecondLoader->isEnd();
}

void ProductSequence::unk1()
{
    drawTop(true);
}

void ProductSequence::drawTop(bool isMain)
{
    if (mSoftResetCounter <= 1) {
        if (!isMain) {
            al::Sequence::unk2();
        } else {
            al::Sequence::unk1();
        }
        sead::Viewport* viewport = al::getUpperViewport();
        mScreenCaptureExecutor->tryDrawUpper(viewport, isMain);
        rp::setLayoutProjection(mLayoutKit, isMain, 0);
        mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
        mLayoutKit->draw((const char*)data_003A8E28);
    } else {
        sead::Viewport* viewport2 = al::getUpperViewport();
        mScreenCaptureExecutor->tryDrawUpper(viewport2, isMain);
        rp::setLayoutProjection(mLayoutKit, isMain, 0);
        mLayoutKit->drawList((const char*)data_003A8E28, "\202\121\202\143\203\134\203\164\203\147\203\212\203\132\203\142\203\147" /* ２Ｄソフトリセット */);
    }
    mScreenCaptureExecutor->tryCaptureUpper(isMain);
}

void ProductSequenceNrvMysteryBox::execute(al::NerveKeeper* a1)
{
    ((ProductSequence*)a1->mHost)->exeMysteryBox();
}

void ProductSequenceNrvSoftReset::execute(al::NerveKeeper* a1)
{
    ((ProductSequence*)a1->mHost)->exeSoftReset();
}

void ProductSequence::init()
{
    al::FunctorBase functorBase;
    s32 loadFunctor[2];
    al::pushSoundHeapLevel("\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
    rp::setPlayerSound_001A7008(rp::isPlayerLuigi());
    mStartParam = new ProductStageStartParam();
    void* layoutKit = operator new(0x18);
    void* p3 = layoutKit;
    if (p3) {
        layoutKit = p3;
        new (layoutKit) al::LayoutKit(rp::getFontHolder());
    }
    mLayoutKit = (al::LayoutKit*)layoutKit;
    field<s32>(layoutKit, 0x14) = (s32)al::getLayoutSystem();
    mLayoutKit->createExecuteDirector(0x100);
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLayoutKit);
    mWipeHolder = new WipeHolder(layoutInitInfo);
    mStateTitle = new ProductStateTitle(this, (s32)mStartParam, layoutInitInfo);
    mStateOpening = new ProductStateOpening(this);
    mStateCourseSelect = new ProductStateCourseSelect(this, mStartParam, layoutInitInfo);
    mStateStage = new ProductStateStage(this, mStartParam, layoutInitInfo);
    mStateKinopioHouse = new ProductStateKinopioHouse(this, mStartParam, layoutInitInfo);
    mStateMysteryBox = new ProductStateMysteryBox(this, mStartParam);
    mStateEnding = new ProductStateEnding(this, mStartParam);
    mStateGameOverRoom = new ProductStateKinopioGameOver(this);
    initNerve(&sProductSequenceNrvTitle, 8);
    al::initNerveState((al::IUseNerve*)this, mStateTitle, &sProductSequenceNrvTitle, "Title");
    al::initNerveState((al::IUseNerve*)this, mStateOpening, &sProductSequenceNrvOpening, "Opening");
    al::initNerveState((al::IUseNerve*)this, mStateCourseSelect, &sProductSequenceNrvCourseSelect, "CourseSelect");
    al::initNerveState((al::IUseNerve*)this, mStateStage, &sProductSequenceNrvStage, "Stage");
    al::initNerveState((al::IUseNerve*)this, mStateKinopioHouse, &sProductSequenceNrvKinopioHouse, "KinopioHouse");
    al::initNerveState((al::IUseNerve*)this, mStateMysteryBox, &sProductSequenceNrvMysteryBox, "MysteryBox");
    al::initNerveState((al::IUseNerve*)this, mStateEnding, &sProductSequenceNrvEnding, "Ending");
    al::initNerveState((al::IUseNerve*)this, mStateGameOverRoom, &sProductSequenceNrvGameOverRoom, "GameOverRoom");
    rp::createSaveDataAccessSequence(layoutInitInfo);
    mLayoutKit->createExecutorListTable();
    void* playerLoadThread = operator new(16);
    void* p14 = playerLoadThread;
    if (p14) {
        field<s32>(loadFunctor, 0x4) = (s32)&rp::switchPlayerCharacter;
        field<s32>(loadFunctor, 0x0) = (s32)data_003D5A2C;
        new (p14) al::AsyncFunctorThread("\203\166\203\214\203\103\203\204\201\133\223\307\202\335\215\236\202\335\203\130\203\214\203\142\203\150" /* プレイヤー読み込みスレッド */, *(al::FunctorBase*)loadFunctor, sProductSequenceThreadPriorities[5]);
        playerLoadThread = p14;
    }
    mPlayerLoadThread = (al::AsyncFunctorThread*)playerLoadThread;
    void* secondResourceThread = operator new(16);
    if (!secondResourceThread) {
        mSecondResourceThread = (al::AsyncFunctorThread*)secondResourceThread;
    } else {
        s32 v47 = data_003A8E24;
        functorBase.mFunction = data_003A8E20;
        functorBase.mFunctionAdjustment = v47;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5C4C;
        functorBase.mObject = this;
        new (secondResourceThread) al::AsyncFunctorThread("\221\346\223\361\217\355\222\223\203\212\203\134\201\133\203\130\215\354\220\254\203\130\203\214\203\142\203\150" /* 第二常駐リソース作成スレッド */, functorBase, sProductSequenceThreadPriorities[5]);
        mSecondResourceThread = (al::AsyncFunctorThread*)secondResourceThread;
    }
    mAudioKeeper = al::createAudioKeeper("ProductSequence", 4);
    void* screenCapture = operator new(0xC);
    void* p19 = screenCapture;
    if (p19) {
        sead::FrameBufferCtr* frameBufferCtr = al::getLowerFrameBuffer();
        new (p19) al::ScreenCaptureExecutor(al::getUpperFrameBuffer(), frameBufferCtr);
        screenCapture = p19;
    }
    mScreenCaptureExecutor = (al::ScreenCaptureExecutor*)screenCapture;
    rp::setPlayerSound(rp::isPlayerLuigi());
}

// Counts how long nobody touches the controls: after three minutes the date in the save data is set anew.
void ProductSequence::update()
{
    al::Sequence::update();
    mLayoutKit->update();
    if (al::getPadIdleFrame(0) == 0) {
        mIdleCounter = 0;
    } else {
        mIdleCounter++;
        if (mIdleCounter > (0x600 - 6 * 0x1F) * 8) {
            updateGameDataDate();
            mIdleCounter = 0;
        }
    }
    if (!al::isNerve((al::LiveActor*)this, &sProductSequenceNrvSoftReset)) {
        ProductStateTitle* stateTitle = mStateTitle;
        if (stateTitle->mIsDead || stateTitle->isEndInit()) {
            if (mSoftResetCounter <= 0) {
                if (!rp::isPadHoldSoftReset(0)) return;
                mWipeHolder->startCloseSoftReset();
                mScreenCaptureExecutor->requestCapture(false);
                rp::fadeOutSoundForSoftReset();
            }
            if (isEnableSoftReset()) al::setNerve((al::LiveActor*)this, &sProductSequenceNrvSoftReset);
            mSoftResetCounter++;
        }
    }
}

void ProductSequence::unk3()
{
    if (mSoftResetCounter <= 1) {
        al::Sequence::unk3();
        sead::Viewport* viewport = al::getLowerViewport();
        mScreenCaptureExecutor->tryDrawLower(viewport);
        mLayoutKit->endInit();
        mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */);
        mLayoutKit->draw("\202\121\202\143\201\151\211\272\211\346\226\312\201\152" /* ２Ｄ（下画面） */);
    } else {
        sead::Viewport* viewport2 = al::getLowerViewport();
        mScreenCaptureExecutor->tryDrawLower(viewport2);
        mLayoutKit->endInit();
        mLayoutKit->drawList("\202\121\202\143\201\151\211\272\211\346\226\312\201\152" /* ２Ｄ（下画面） */, "\202\121\202\143\203\134\203\164\203\147\203\212\203\132\203\142\203\147\201\151\211\272\211\346\226\312\201\152" /* ２Ｄソフトリセット（下画面） */);
    }
    mScreenCaptureExecutor->tryCaptureLower();
}

void ProductSequenceNrvStage::execute(al::NerveKeeper* a1)
{
    ((ProductSequence*)a1->mHost)->exeStage();
}

void ProductSequence::unk2()
{
    drawTop(false);
}

ProductSequence::ProductSequence(const char* name)
    : al::Sequence(name)
{
    mStartParam = NULL;
    unk14C = 0;
    mLayoutKit = NULL;
    mWipeHolder = NULL;
    mScreenCaptureExecutor = NULL;
    mNextNerve = NULL;
    mStateTitle = NULL;
    mStateOpening = NULL;
    mStateCourseSelect = NULL;
    mStateStage = NULL;
    mStateKinopioHouse = NULL;
    mStateMysteryBox = NULL;
    mStateEnding = NULL;
    mStateGameOverRoom = NULL;
    mPlayerLoadThread = NULL;
    mSecondResourceThread = NULL;
    mAudioKeeper = NULL;
    mSoftResetCounter = 0;
    mIdleCounter = 0;
}

void WipeHolder::closeEndCurtain()
{
    mWipeCurtain->closeEnd();
}

WipeHolder::WipeHolder(const al::LayoutInitInfo& info)
{
    mFadeBlack = NULL;
    mFadeWhite = NULL;
    mWipeRing = NULL;
    mWipeKinopio = NULL;
    mWipeBox = NULL;
    mWipeSpecialDokan = NULL;
    mWipeCurtain = NULL;
    mFadeSoftReset = NULL;
    mWipeCurtain = new DualWipe("\203\112\201\133\203\145\203\223\203\217\203\103\203\166" /* カーテンワイプ */, "WipeCurtain", "WipeCurtainD", info, 0);
    mTitleLogo = new TitleLogo(info);
    mFadeBlack = new DualWipe("\215\225\203\164\203\106\201\133\203\150" /* 黒フェード */, "WipeFadeBlack", "WipeFadeBlackD", info, 0);
    mFadeWhite = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", info, 0);
    mWipeRing = new DualWipe("\203\212\203\223\203\117\203\217\203\103\203\166" /* リングワイプ */, "WipeRing", "WipeRingD", info, 0);
    mWipeKinopio = new DualWipe("\203\114\203\155\203\163\203\111\203\156\203\105\203\130\203\217\203\103\203\166" /* キノピオハウスワイプ */, "WipeKinopio", "WipeRingD", info, 0);
    mWipeBox = new DualWipe("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\203\217\203\103\203\166" /* ミステリーボックスワイプ */, "WipeBox", "WipeRingD", info, 0);
    mWipeSpecialDokan = new DualWipe("\203\130\203\171\203\126\203\203\203\213\223\171\212\307\203\217\203\103\203\166" /* スペシャル土管ワイプ */, "WipeSpecialDokan", "WipeRingD", info, 0);
    mFadeSoftReset = new DualWipe("\203\134\203\164\203\147\203\212\203\132\203\142\203\147\203\164\203\106\201\133\203\150" /* ソフトリセットフェード */, "WipeFadeBlack", "WipeFadeBlackD", info, (s32)"SoftReset");
    al::hidePane(mWipeCurtain->mUpperWipe, "CourseInfo");
    al::hidePane(mWipeCurtain->mUpperWipe, "BestTime");
    TitleLogo* titleLogo7 = mTitleLogo;
    titleLogo7->kill();
}

void rp::fadeOutSoundForSoftReset()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) soundSystem->mMasterVolume->startFadeOut(1, 6);
    }
}

void rp::setPlayerSound_001A7008(bool isLuigi)
{
    SoundSystem* soundSystem = getSoundSystem();
    if (!isLuigi) {
        soundSystem->mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundMario;
        soundSystem->mSoundDirector->mPlayerSoundReplacer = &sPlayerSoundReplacer;
        field<s32>(soundSystem->mResourceLoader, 0x18) = (s32)&sPlayerSoundReplacer;
        al::requestLoadSoundItem(0x3000000);
        return;
    }
    soundSystem->mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundLuigi;
    soundSystem->mSoundDirector->mPlayerSoundReplacer = (PlayerSoundReplacer*)&sLuigiSoundReplacer;
    field<s32>(soundSystem->mResourceLoader, 0x18) = (s32)&sLuigiSoundReplacer;
    al::requestLoadSoundItem(0x3000001);
}

s32 al::getPadIdleFrame(s32 port)
{
    sead::ControllerBase* controllerBase = al::getPadReplayInput(port);
    if (!controllerBase) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        if ((u32)sControllerMgr2->mControllers.mPtrNum > (u32)port) {
            sead::Controller* controller = sControllerMgr2->mControllers.unsafeAt(port);
            if (controller) {
                controllerBase = &controller->mBase;
                return controllerBase->mIdleFrame;
            }
        }
        controllerBase = NULL;
    }
    return controllerBase->mIdleFrame;
}

void al::ScreenCapture::captureUpper(bool isMain)
{
    u32 srcAddress;
    s32 srcWidth;
    s32 dstWidth;
    s32 dstInterval;
    s32 totalSize;
    void* dstBuffer;
    s32 srcInterval;
    sead::FrameBufferCtr* upperFrameBuffer = mUpperFrameBuffer;
    bool isDepth = mIsDepth;
    s32 colorWidth = upperFrameBuffer->mRenderBuffer.mColorWidth;
    s32 roundedWidth = colorWidth + ((u32)(colorWidth >> 0x1F) >> 0x1D);
    s32 paddingTiles = (u32)(0x100 - colorWidth) >> 3;
    s32 imageSize = colorWidth * upperFrameBuffer->mRenderBuffer.mColorHeight << 2;
    if (!isMain) {
        u32 subSrcAddress = isDepth ? (s32)upperFrameBuffer->mRenderBuffer.mDepthAddress : (s32)upperFrameBuffer->mRenderBuffer.mColorAddress;
        void* buffer = mUpperSubBuffer->mBuffer;
        nngx::splitDrawCmdlistIfUsed();
        srcWidth = roundedWidth >> 3 << 8;
        dstWidth = srcWidth;
        dstInterval = paddingTiles << 8;
        totalSize = imageSize;
        dstBuffer = buffer;
        srcInterval = 0;
        srcAddress = subSrcAddress;
    } else {
        u32 mainSrcAddress = !isDepth ? (s32)upperFrameBuffer->mRenderBuffer.mColorAddress : (s32)upperFrameBuffer->mRenderBuffer.mDepthAddress;
        void* buffer2 = mUpperMainBuffer->mBuffer;
        nngx::splitDrawCmdlistIfUsed();
        srcWidth = roundedWidth >> 3 << 8;
        dstWidth = srcWidth;
        dstInterval = paddingTiles << 8;
        totalSize = imageSize;
        dstBuffer = buffer2;
        srcInterval = 0;
        srcAddress = mainSrcAddress;
    }
    nngxAddBlockImageCopyCommand(srcAddress, srcWidth, srcInterval, (s32)dstBuffer, dstWidth, dstInterval, totalSize);
}

void al::ScreenCapture::captureLower()
{
    nn::gr::RenderBuffer* renderBuffer = &mLowerFrameBuffer->mRenderBuffer;
    s32 colorWidth = renderBuffer->mColorWidth;
    void* buffer = mLowerBuffer->mBuffer;
    u32 srcAddress = !mIsDepth ? (s32)renderBuffer->mColorAddress : (s32)renderBuffer->mDepthAddress;
    s32 totalSize = colorWidth * renderBuffer->mColorHeight << 2;
    nngx::splitDrawCmdlistIfUsed();
    s32 lineSize = (s32)(colorWidth + ((u32)(colorWidth >> 0x1F) >> 0x1D)) >> 3 << 8;
    nngxAddBlockImageCopyCommand(srcAddress, lineSize, 0, (s32)buffer, lineSize, (u32)(0x100 - colorWidth) >> 3 << 8, totalSize);
}

// L, R and Start.
bool rp::isPadHoldSoftReset(s32 port)
{
    s32 isHold;
    if (al::isPadHold(port, 0x2000) && al::isPadHold(port, 0x4000) && al::isPadHold(port, 0x800)) {
        isHold = 1;
    } else {
        isHold = 0;
    }
    return isHold;
}

bool al::ScreenCaptureExecutor::tryCaptureUpper(bool isMain)
{
    bool isRequestUpperSub;
    if (!isMain) {
        isRequestUpperSub = mIsRequestUpperSub;
        if (!isRequestUpperSub) return isRequestUpperSub;
    } else {
        isRequestUpperSub = mIsRequestUpperMain;
        if (!isRequestUpperSub) return isRequestUpperSub;
    }
    mScreenCapture->captureUpper(isMain);
    if (isMain) {
        mIsRequestUpperMain = false;
        mIsDrawUpperMain = true;
    } else {
        mIsRequestUpperSub = false;
    }
    isRequestUpperSub = true;
    if (!isMain) mIsDrawUpperSub = true;
    return isRequestUpperSub;
}

void al::ScreenCaptureExecutor::tryCaptureLower()
{
    if (mIsRequestLower) {
        mScreenCapture->captureLower();
        mIsRequestLower = false;
        mIsDrawLower = true;
    }
}

void al::ScreenCaptureExecutor::requestCaptureUpper(bool isStopDraw)
{
    mIsRequestUpperMain = true;
    mIsRequestUpperSub = true;
    if (isStopDraw) {
        mIsDrawUpperMain = false;
        mIsDrawUpperSub = false;
    }
}

void al::ScreenCaptureExecutor::requestCapture(bool isStopDraw)
{
    mIsRequestUpperMain = true;
    mIsRequestUpperSub = true;
    mIsRequestLower = true;
    if (isStopDraw) {
        mIsDrawUpperMain = false;
        mIsDrawUpperSub = false;
        mIsDrawLower = false;
    }
}

al::ScreenCaptureExecutor::ScreenCaptureExecutor(sead::FrameBufferCtr* upperFrameBuffer, sead::FrameBufferCtr* lowerFrameBuffer)
{
    mScreenCapture = NULL;
    mIsRequestUpperMain = false;
    mIsRequestUpperSub = false;
    mIsDrawUpperMain = false;
    mIsDrawUpperSub = false;
    mIsDrawLower = false;
    mScreenCapture = new al::ScreenCapture(upperFrameBuffer, lowerFrameBuffer, false);
}

s32 al::isCreatedSceneResourceHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    s32 sceneResourceHeap = (s32)systemKit->mMemorySystem->mSceneResourceHeap;
    if (sceneResourceHeap != 0) sceneResourceHeap = 1;
    return sceneResourceHeap;
}

void al::drawCapturedTexture(sead::Viewport* viewport, sead::DirectTextureCtr* texture, const sead::Vector3f& center, f32 width, f32 height, f32 u, f32 v, f32 uSize, f32 vSize)
{
    sead::PrimitiveQuadArg primitiveQuadArg;
    sead::Matrix34f modelMtx;
    s32 drawWork[43];
    s32 b98[22];
    sead::PrimitiveUvArg primitiveUvArg;
    new (drawWork) sead::OrthoProjection(0.0f, 10000.0f, *viewport);
    new (b98) sead::OrthoCamera((sead::OrthoProjection*)drawWork);
    primitiveQuadArg.mCenter = *&sead::Vector3f::zero;
    copy<2>(&primitiveQuadArg.mSize, (void*)&sead::Vector3f::ones);
    f32 g = sColorWhite.g;
    f32 b = sColorWhite.b;
    f32 a = sColorWhite.a;
    primitiveQuadArg.mStartColor.r = sColorWhite.r;
    primitiveQuadArg.mStartColor.g = g;
    primitiveQuadArg.mStartColor.b = b;
    primitiveQuadArg.mStartColor.a = a;
    f32 g2 = sColorWhite.g;
    f32 b2 = sColorWhite.b;
    f32 a3 = sColorWhite.a;
    primitiveQuadArg.mEndColor.r = sColorWhite.r;
    primitiveQuadArg.mEndColor.g = g2;
    primitiveQuadArg.mEndColor.b = b2;
    primitiveQuadArg.mEndColor.a = a3;
    primitiveQuadArg.mIsHorizontal = false;
    primitiveQuadArg.mSize.x = width;
    primitiveQuadArg.mSize.y = height;
    primitiveQuadArg.mCenter.x = center.x;
    primitiveQuadArg.mCenter.y = center.y;
    primitiveQuadArg.mCenter.z = center.z;
    primitiveUvArg.mOffset.x = 0.0f;
    primitiveUvArg.mOffset.y = 0.0f;
    primitiveUvArg.mSize.x = 1.0f;
    primitiveUvArg.mSize.y = 1.0f;
    primitiveUvArg.mSize.x = uSize;
    primitiveUvArg.mSize.y = vSize;
    primitiveUvArg.mOffset.x = u;
    primitiveUvArg.mOffset.y = v;
    sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
    sPrimitiveRenderer2->setCamera(*(sead::Camera*)b98);
    sPrimitiveRenderer2->setProjection(*(sead::Projection*)drawWork);
    sPrimitiveRenderer2->setViewport(*viewport);
    nn::math::MTX34Copy(&modelMtx, &sIdentityMatrix34);
    modelMtx.m[0][0] = 0.0f;
    modelMtx.m[1][0] = 1.0f;
    modelMtx.m[2][0] = 0.0f;
    modelMtx.m[0][1] = -1.0f;
    modelMtx.m[1][1] = 0.0f;
    modelMtx.m[2][1] = 0.0f;
    modelMtx.m[0][2] = 0.0f;
    modelMtx.m[1][2] = 0.0f;
    modelMtx.m[2][2] = 1.0f;
    sPrimitiveRenderer2->setModelMatrix(modelMtx);
    sPrimitiveRenderer2->begin();
    sPrimitiveRenderer2->drawTexturedQuad(texture, primitiveQuadArg, primitiveUvArg);
    sPrimitiveRenderer2->end();
    sPrimitiveRenderer2->setModelMatrix(sIdentityMatrix34);
}

void nngxAddBlockImageCopyCommand(u32 srcAddr, s32 srcWidth, s32 srcInterval, u32 dstAddr, s32 dstWidth, s32 dstInterval, s32 totalSize)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_TextureCopy;
    commandRequest->mArgs[0] = srcAddr;
    commandRequest->mArgs[1] = dstAddr;
    commandRequest->mArgs[2] = totalSize;
    field<u16>(commandRequest, 0x10) = srcInterval >> 4;
    field<u16>(commandRequest, 0x12) = srcWidth >> 4;
    field<u16>(commandRequest, 0x14) = dstInterval >> 4;
    field<u16>(commandRequest, 0x16) = dstWidth >> 4;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum++;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

sead::Viewport* al::getLowerViewport()
{
    return &al::getApplication()->mLowerViewport;
}

void WipeHolder::startCloseSoftReset()
{
    mFadeSoftReset->startClose(0x2D);
}

sead::FrameBufferCtr* al::getUpperFrameBuffer()
{
    Application* application = al::getApplication();
    sead::GameFrameworkCtrStereo* framework = application->mFramework;
    return framework->getMethodFrameBuffer(cMethodType_TopAppDrawFinal);
}

sead::FrameBufferCtr* al::getLowerFrameBuffer()
{
    Application* application = al::getApplication();
    sead::GameFrameworkCtrStereo* framework = application->mFramework;
    return framework->getMethodFrameBuffer(cMethodType_BottomAppDrawFinal);
}

bool ProductSequence::isDisposable()
{
    bool v3;
    if (!al::isNerve((al::LiveActor*)this, &sProductSequenceNrvSoftReset)) {
        ProductStateTitle* stateTitle = mStateTitle;
        if (stateTitle->mIsDead || stateTitle->isEndInit()) goto L12;
    }
    v3 = isEnableSoftReset();
    if (!v3) return v3;
L12:;
    v3 = true;
    return v3;
}

s32 ProductSequence::unk4()
{
    s32 v2;
    if (!isEnableApplet()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool ProductSequence::isEnableApplet()
{
    if (rp::isActiveSaveDataAccess()) return false;
    return al::Sequence::isEnableApplet();
}

bool ProductSequence::isEnableSoftReset()
{
    bool v2;
    if (!rp::isActiveSaveDataAccess()) {
        v2 = al::isDoneSaveData();
        if (!v2) return v2;
        if (!rp::isWritingPhoto()) {
            ProductStateTitle* stateTitle = mStateTitle;
            if (!stateTitle->mIsDead) return stateTitle->isEnableSoftReset();
            ProductStateOpening* stateOpening = mStateOpening;
            if (!stateOpening->mIsDead) return stateOpening->isEnableSoftReset();
            ProductStateCourseSelect* stateCourseSelect = mStateCourseSelect;
            if (!stateCourseSelect->mIsDead) return stateCourseSelect->isEnableSoftReset();
            ProductStateStage* stateStage = mStateStage;
            if (!stateStage->mIsDead) return stateStage->isEnableSoftReset();
            ProductStateKinopioHouse* stateKinopioHouse = mStateKinopioHouse;
            if (!stateKinopioHouse->mIsDead) return stateKinopioHouse->isEnableSoftReset();
            ProductStateMysteryBox* stateMysteryBox = mStateMysteryBox;
            if (!stateMysteryBox->mIsDead) return stateMysteryBox->isEnableSoftReset();
            ProductStateEnding* stateEnding = mStateEnding;
            if (!stateEnding->mIsDead) return stateEnding->isEnableSoftReset();
            ProductStateKinopioGameOver* stateGameOverRoom = mStateGameOverRoom;
            if (!stateGameOverRoom->mIsDead) return stateGameOverRoom->isEnableSoftReset();
            bool v12 = al::isNerve((al::LiveActor*)this, &sProductSequenceNrvSave);
            if (v12) v12 = true;
            return v12;
        }
    }
    v2 = false;
    return v2;
}

bool ProductStateTitle::isEnableSoftReset()
{
    bool v8;
    if (!al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvWipeOpen) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvWipeOpenFirst) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllConfirmFirst) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllConfirmSecond) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllFormat) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllWait) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvRemoveAllResult)) {
        v8 = al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvTitle);
        if (v8) return mTitleScene->isEndSecondLoad();
    } else {
        v8 = true;
    }
    return v8;
}

bool ProductStateTitle::isEndInit()
{
    s32 v3;
    if (!al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvLoadFirst) && !al::isNerve((al::LiveActor*)this, &sProductStateTitleNrvLoad)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

bool ProductStateEnding::isEnableSoftReset()
{
    bool v3;
    if (!al::isNerve((al::LiveActor*)this, &sProductStateEndingNrvPlayEndRoll) && !al::isNerve((al::LiveActor*)this, &sProductStateEndingNrvPlayLetter)) {
        v3 = al::isNerve((al::LiveActor*)this, &sProductStateEndingNrvSave);
        if (!v3) return v3;
    }
    v3 = true;
    return v3;
}

bool rp::isActiveSaveDataAccess()
{
    s32 v3;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    SaveDataAccessSequence* saveDataAccessSequence = gameDataHolder->mSaveDataAccessSequence;
    if (!al::isNerve((al::LiveActor*)saveDataAccessSequence, &sSaveDataAccessSequenceNrvWait) && !al::isNerve((al::LiveActor*)saveDataAccessSequence, &sSaveDataAccessSequenceNrvSaveCompleted)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

bool ProductStateCourseSelect::isEndToTitle()
{
    return al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvEndToTitle);
}

bool ProductStateCourseSelect::isEnableSoftReset()
{
    s32 v6;
    if (!al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvPlayWorldDemo) && !al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvPlayDemo)) {
        if (!al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvPlay)) {
            if (!al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadStageClear) && !al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadDemo)) {
                v6 = al::isNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadMiss);
                if (v6 == 0) return v6;
            }
            al::InitializeThread* initThread = mInitThread;
            if (initThread && initThread->tryWaitDone()) return true;
            return false;
        }
        v6 = al::isCreatedSceneResourceHeap() ^ 1;
        return v6;
    }
    return true;
}

bool ProductStateKinopioGameOver::isEnableSoftReset()
{
    bool v = al::isNerve((al::LiveActor*)this, &sProductStateKinopioGameOverNrvPlay);
    if (v) v = true;
    return v;
}

bool ProductStateKinopioHouse::isEnableSoftReset()
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sProductStateKinopioHouseNrvPlay)) {
        v2 = al::isNerve((al::LiveActor*)this, &sProductStateKinopioHouseNrvPlayPhotoAlbum);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

void al::LayoutKit::drawList(const char* tableName, const char* listName)
{
    mExecuteDirector->drawList(tableName, listName);
}

bool al::isDoneSaveData()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::SaveDataDirector* saveDataDirector = systemKit->mSaveDataDirector;
    return !saveDataDirector->mIsInvalid && saveDataDirector->mSequence ? 0 : 1;
}

void al::ScreenCapture::drawUpper(sead::Viewport* viewport, bool isMain)
{
    sead::Vector3f vector;
    if (isMain) {
        drawUpperMain(viewport);
        return;
    }
    s32* p = &mUpperFrameBuffer->mRenderBuffer.mColorWidth;
    sead::DirectTextureCtr* upperSubTexture = mUpperSubTexture;
    f32 x = (f32)*p;
    f32 x2 = (f32)p[1];
    s32 v = upperSubTexture->getWidth();
    sead::DirectTextureCtr* upperSubTexture2 = mUpperSubTexture;
    s32 height = upperSubTexture2->getHeight();
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sGraphics2->setDepthTestEnableImpl_(false);
    sGraphics2->setDepthWriteEnableImpl_(false);
    sGraphics2->setBlendEnableImpl_(false);
    sGraphics2->setAlphaTestEnableImpl_(false);
    sGraphics2->setStencilTestEnableImpl_(false);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::drawCapturedTexture(viewport, mUpperSubTexture, vector, x, x2, 0.0f, ((f32)height - x2) / (f32)height, x / (f32)v, x2 / (f32)height);
}

void al::ScreenCapture::drawLower(sead::Viewport* viewport)
{
    sead::Vector3f vector;
    sead::DirectTextureCtr* lowerTexture = mLowerTexture;
    s32 v = lowerTexture->getWidth();
    sead::DirectTextureCtr* lowerTexture2 = mLowerTexture;
    s32 height = lowerTexture2->getHeight();
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sGraphics2->setDepthTestEnableImpl_(false);
    sGraphics2->setDepthWriteEnableImpl_(false);
    sGraphics2->setBlendEnableImpl_(false);
    sGraphics2->setAlphaTestEnableImpl_(false);
    sGraphics2->setStencilTestEnableImpl_(false);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::drawCapturedTexture(viewport, mLowerTexture, vector, 240.0f, 480.0f, 0.0f, ((f32)height - 480.0f) / (f32)height, 240.0f / (f32)v, 480.0f / (f32)height);
}

void al::ScreenCaptureExecutor::tryDrawLower(sead::Viewport* viewport)
{
    if (!mIsDrawLower) return;
    mScreenCapture->drawLower(viewport);
}

void al::ScreenCaptureExecutor::tryDrawUpper(sead::Viewport* viewport, bool isMain)
{
    if (!isMain) {
        if (mIsDrawUpperSub) goto L9;
    } else if (mIsDrawUpperMain) {
        goto L9;
    }
    return;
L9:;
    mScreenCapture->drawUpper(viewport, isMain);
}

void ProductSequenceNrvTitle::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!isGameDataFlagOn("\203\111\201\133\203\166\203\152\203\223\203\117\216\300\215\163" /* オープニング実行 */)) {
        al::setNerve((al::LiveActor*)host, &sProductSequenceNrvOpening);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvCourseSelect);
}

void ProductSequenceNrvEnding::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    if (!rp::isPlayerCharacterLuigi()) {
        al::setNerve((al::LiveActor*)host, &sProductSequenceNrvTitle);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvLoadPlayer);
}

void ProductSequenceNrvOpening::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvCourseSelect);
}

void ProductSequenceNrvCourseSelect::execute(al::NerveKeeper* a1)
{
    s32 b10[2];
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (al::updateNerveState((al::IUseNerve*)host)) {
        if (!host->mStateCourseSelect->isEndToTitle()) {
            new (b10) CourseId(host->mStartParam->calcSerialIndex());
            if (((CourseId*)b10)->isStage()) {
                al::setNerve((al::LiveActor*)host, &sProductSequenceNrvStage);
                return;
            }
            if (((CourseId*)b10)->isKinopioHouse()) {
                al::setNerve((al::LiveActor*)host, &sProductSequenceNrvKinopioHouse);
                return;
            }
            if (((CourseId*)b10)->isMysteryBox()) al::setNerve((al::LiveActor*)host, &sProductSequenceNrvMysteryBox);
        } else {
            if (!rp::isPlayerCharacterLuigi()) {
                al::setNerve((al::LiveActor*)host, &sProductSequenceNrvTitle);
                return;
            }
            al::setNerve((al::LiveActor*)host, &sProductSequenceNrvLoadPlayer);
        }
    }
}

void ProductSequenceNrvGameOverRoom::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvCourseSelect);
}

void ProductSequenceNrvKinopioHouse::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    host->mStateCourseSelect->mReturnType = cCourseSelectReturnType_KinopioHouse;
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvCourseSelect);
}

void ProductSequenceNrvLoadPlayer::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mWipeHolder->tryCloseFadeBlack(-1);
        rp::removePlayerResourceAndSound();
        host->mPlayerLoadThread->start();
    }
    if (!host->mPlayerLoadThread->mIsDone) return;
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvTitle);
}

void ProductSequenceNrvSave::execute(al::NerveKeeper* a1)
{
    ProductSequence* host = (ProductSequence*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ProductStageStartParam* startParam = host->mStartParam;
        s32 courseIndex = host->mStartParam->calcSerialIndex(startParam->getWorldIndex(), 0);
        host->mStartParam->setCourse(courseIndex);
        rp::setCurrentCourseIndex(courseIndex);
        rp::startSaveDataSave("SaveData_Save", false);
    }
    if (!rp::updateSaveDataAccess()) return;
    if (host->mNextNerve != &sProductSequenceNrvTitle) {
        host->mWipeHolder->closeEndCurtain();
        al::setNerve((al::LiveActor*)host, host->mNextNerve);
        return;
    }
    if (!rp::isPlayerCharacterLuigi()) {
        al::setNerve((al::LiveActor*)host, &sProductSequenceNrvTitle);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sProductSequenceNrvLoadPlayer);
}
