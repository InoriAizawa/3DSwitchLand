#include "Sequence/GfxVramPosition.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterMarioInfo.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Layout/WindowSave.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Nerve/CourseSelectSceneNrvChangePlayer.hpp"
#include "Library/Nerve/CourseSelectSceneNrvStart.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvChangePlayer.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvChangeWorld.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvEnterCourse.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvEnterDokan.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvRunToNextWorld.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvRunToWorld.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvChangePlayer.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvDokanAppear.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvDokanOut.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvKinopioHouse.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvKinopioHousePresent.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvKoopaRunaway.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvMysteryBoxClear.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvMysteryBoxMiss.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvOpening.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSpecialDokan.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvWorldChange.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvChangePlayer.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvDestroy.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoad.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadDemo.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadEnd.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadMiss.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoadStageClear.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvPlay.hpp"
#include "Library/Nerve/StageClearInfoNrvHide.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Resource/FileLoaderLock.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ViewportFrameBufferPos.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Sound/SoundResourceLoaderIsExistLevel.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/RestartObj.hpp"
#include "Raw.hpp"
#include "Save/CollectCoin.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/CourseSelectStateExitChangeWorld.hpp"
#include "Scene/CourseSelectStateExitEnter.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/CourseSelectStateStartStageClear.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/CourseSelectReturnType.hpp"
#include "Sequence/CourseSelectStartType.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sound/BgmStartByName.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

// Sets the save file's flag for the world; the first one needs none.
void rp::openWorld(s32 worldIndex)
{
    s32 courseId[2];
    s32 flagCourseId[2];
    field<s32>(courseId, 0x0) = worldIndex;
    field<s32>(courseId, 0x4) = 0;
    if (((CourseId*)courseId)->getWorldNumber() != 1) {
        sead::FormatFixedSafeString<64> flagName;
        field<s32>(flagCourseId, 0x0) = worldIndex;
        field<s32>(flagCourseId, 0x4) = 0;
        if (!((CourseId*)flagCourseId)->isSpecialWorld()) {
            flagName.format("\203\217\201\133\203\213\203\150%02d\203\111\201\133\203\166\203\223" /* ワールド%02dオープン */, ((CourseId*)flagCourseId)->getWorldNumber());
        } else {
            flagName.format("\203\130\203\171\203\126\203\203\203\213\203\217\201\133\203\213\203\150%02d\203\111\201\133\203\166\203\223" /* スペシャルワールド%02dオープン */, ((CourseId*)flagCourseId)->getWorldNumber());
        }
        const char* flag = flagName.cstr();
        getGameDataHolder()->getCurrentFile()->onFlag(flag);
    }
}

bool rp::isKinopioHousePresentTaken(s32 serialIndex)
{
    s32 courseId[2];
    bool isTaken;
    new (courseId) CourseId(serialIndex);
    if (((CourseId*)courseId)->isKinopioHouseAlbum()) {
        isTaken = false;
    } else {
        KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
        isTaken = kinopioHousePresent->mIsTaken;
        if (isTaken) isTaken = true;
    }
    return isTaken;
}

void CourseSelectScene::startDokanAppear()
{
    mStateStart->startDokanAppear();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startStageClear()
{
    mStateStart->startStageClear();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startChangePlayer()
{
    mStateStart->startChangePlayer();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startKoopaRunaway()
{
    mStateStart->startKoopaRunaway();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startMysteryBoxMiss()
{
    mStateStart->startMysteryBoxMiss();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startKinopioHouse()
{
    mStateStart->startKinopioHouse();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startMysteryBoxClear()
{
    mStateStart->startMysteryBoxClear();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startDokanOut()
{
    mStateStart->startDokanOut();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startOpening()
{
    mStateStart->startOpening();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startWorldChange()
{
    mStateStart->startWorldChange();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void CourseSelectScene::startSpecialDokanMessage()
{
    mStateStart->startSpecialDokanMessage();
    al::setNerve((al::LiveActor*)this, &sCourseSelectSceneNrvStart);
}

void WipeHolder::startCloseSpecialDokan()
{
    if (mFadeSoftReset->isActive() || isAnyActive()) return;
    mWipeSpecialDokan->tryStartClose(-1);
}

void StageClearInfo::reset()
{
    WipeCurtain* wipeCurtain = mWipeCurtain;
    wipeCurtain->kill();
    al::WipeSimple* wipeCurtainLower = mWipeCurtainLower;
    wipeCurtainLower->kill();
    al::LayoutActor* coinCounter = mCoinCounter;
    coinCounter->kill();
    al::LayoutActor* timeCounter = mTimeCounter;
    timeCounter->kill();
    al::SimpleLayoutAppear* oneUpText = mOneUpText;
    oneUpText->kill();
    al::setNerve((al::LiveActor*)this, &sStageClearInfoNrvHide);
}

void ProductStateCourseSelectNrvPlay::execute(al::NerveKeeper* a1)
{
    s32 b3048[2];
    const char* bgmName;
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        CourseSelectScene* scene = host->mScene;
        scene->appear();
        host->mProductSequence->mCurrentScene = host->mScene;
        switch (host->mStartType) {
        case cCourseSelectStartType_StageClear:
            host->mScene->startStageClear();
            break;
        case cCourseSelectStartType_MysteryBoxClear:
            host->mAudioKeeper->startSeByName("SeSyWipeMysteryCircleOpen", 0);
            host->mScene->startMysteryBoxClear();
            break;
        case cCourseSelectStartType_MysteryBoxMiss:
            host->mAudioKeeper->startSeByName("SeSyWipeMysteryCircleOpen", 0);
            host->mScene->startMysteryBoxMiss();
            break;
        case cCourseSelectStartType_KinopioHouse:
            host->mAudioKeeper->startSeByName("SeSyWipeKinopioCircleOpen", 0);
            host->mScene->startKinopioHouse();
            break;
        case cCourseSelectStartType_WorldJump:
            host->mScene->mLayout->resetFrame();
            break;
        case cCourseSelectStartType_WorldChange:
            host->mScene->startWorldChange();
            break;
        case cCourseSelectStartType_Opening:
            host->mScene->startOpening();
            break;
        case cCourseSelectStartType_KoopaRunaway:
            host->mScene->startKoopaRunaway();
            break;
        case cCourseSelectStartType_DokanAppear:
            host->mScene->startDokanAppear();
            break;
        case cCourseSelectStartType_DokanOut:
            host->mScene->startDokanOut();
            break;
        case cCourseSelectStartType_ChangePlayer:
            host->mScene->startChangePlayer();
            break;
        case cCourseSelectStartType_SpecialDokanMessage:
            host->mScene->startSpecialDokanMessage();
            break;
        case cCourseSelectStartType_None: default:
            break;
        }
        host->mStartType = cCourseSelectStartType_None;
    }
    if (al::isStep((al::IUseNerve*)host, 2)) {
        if (rp::calcClearedCourseNum() == 0) {
            if (rp::isPlayingBgm()) goto LBA;
            bgmName = "World1FirstTime";
        } else {
            CourseId::fromStartParam((CourseId*)b3048, host->mStartParam);
            if (isLastWorldSecondHalf(field<s32>(b3048, 0x0))) {
                bgmName = "World8l";
            } else {
                if (!((CourseId*)b3048)->isSpecialWorld()) {
                    sead::FormatFixedSafeString<32> bgmNameBuffer("World%d", ((CourseId*)b3048)->getWorldNumber());
                    rp::startBgm(bgmNameBuffer.cstr());
                    goto LBA;
                }
                if (isGameDataFlagOn("\203\140\203\203\203\223\203\163\203\111\203\223\203\126\203\142\203\166\217\157\214\273" /* チャンピオンシップ出現 */) && ((CourseId*)b3048)->getWorldNumber() == 8) {
                    bgmName = "Championship";
                } else {
                    sead::FormatFixedSafeString<32> bgmNameBuffer2("World%ds", ((CourseId*)b3048)->getWorldNumber());
                    bgmName = bgmNameBuffer2.cstr();
                }
            }
        }
        rp::startBgm(bgmName);
    }
LBA:;
    CourseSelectScene* scene2 = host->mScene;
    scene2->movement();
    if (host->mScene->isPlayerStageIn()) host->mAudioKeeper->startSeByName("SeSyPlayerStageIn", 0);
    if (host->mScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvDestroy);
}

void ProductStateCourseSelectNrvDestroy::execute(al::NerveKeeper* a1)
{
    s32 courseId[2];
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    ProductStateCourseSelectNrvLoad* nextNerve = &sProductStateCourseSelectNrvLoad;
    s32 isEnd = 0;
    if (host->mScene->isEndToTitle()) {
        nextNerve = (ProductStateCourseSelectNrvLoad*)((u8*)nextNerve + 0x30);
        isEnd = 1;
    } else if (!host->mScene->isChangePlayer()) {
        if (!host->mScene->isWorldJump()) {
            if (!host->mScene->isWorldChange()) {
                if (!host->mScene->isNextWorldAfterKoopa()) {
                    if (!host->mScene->isEnterDokan()) {
                        host->mStartType = cCourseSelectStartType_None;
                        isEnd = 1;
                    } else {
                        host->mAudioKeeper->startSeByName("SeSyDokanIn", 0);
                        host->mStartType = cCourseSelectStartType_DokanOut;
                        bool isDemoPlayed = isGameDataFlagOn("DemoWorldIntervalSpecialStage");
                        WipeHolder* wipeHolder = host->mProductSequence->mWipeHolder;
                        if (!isDemoPlayed) {
                            wipeHolder->tryCloseFadeBlack(0x19);
                            sead::assignString(host->mDemoStageName, "DemoWorldIntervalSpecialStage");
                            nextNerve = (ProductStateCourseSelectNrvLoad*)&sProductStateCourseSelectNrvLoadWorldDemo;
                        } else {
                            wipeHolder->startCloseSpecialDokan();
                        }
                    }
                } else {
                    host->mStartType = cCourseSelectStartType_KoopaRunaway;
                }
            } else {
                host->mStartType = cCourseSelectStartType_WorldChange;
                host->mAudioKeeper->startSeByName("SeSyCsWorldChangeWhiteFade", 0);
                ProductStageStartParam* startParam = host->mStartParam;
                if (startParam->getCourseIndex() == 0) {
                    ProductStageStartParam* startParam2 = host->mStartParam;
                    s32 worldIndex = startParam2->getWorldIndex();
                    sead::FormatFixedSafeString<64> demoName("DemoWorldInterval%02dStage", worldIndex);
                    field<s32>(courseId, 0x0) = worldIndex;
                    field<s32>(courseId, 0x4) = 0;
                    if (!((CourseId*)courseId)->isSpecialWorld() && !isLastWorldSecondHalf(worldIndex) && !isGameDataFlagOn(demoName.cstr())) {
                        const char* demoStageName = demoName.cstr();
                        sead::assignString(host->mDemoStageName, demoStageName);
                        nextNerve = (ProductStateCourseSelectNrvLoad*)&sProductStateCourseSelectNrvLoadWorldDemo;
                    }
                }
            }
        } else {
            host->mProductSequence->mWipeHolder->tryStartOpenCurtain();
            host->mStartType = cCourseSelectStartType_WorldJump;
            host->mAudioKeeper->startSeByName("SeSyCourseWorldJumpButtonLatter", 0);
        }
    } else {
        host->mStartType = cCourseSelectStartType_ChangePlayer;
        nextNerve = (ProductStateCourseSelectNrvLoad*)&sProductStateCourseSelectNrvChangePlayer;
        if (!rp::isPlayerLuigi()) {
            rp::setPlayerCharacterLuigi(true);
            host->mAudioKeeper->startSeByName("SeSyCourseChangeToLuigi", 0);
            host->mLuigiWipe->startClose(-1);
        } else {
            rp::setPlayerCharacterLuigi(false);
            host->mAudioKeeper->startSeByName("SeSyCourseChangeToMario", 0);
            host->mMarioWipe->startClose(-1);
        }
    }
    CourseSelectScene* scene = host->mScene;
    if (scene) delete scene;
    host->mScene = NULL;
    al::destroyCourseSelectResource();
    if ((al::isExistSoundResourceLevel("\203\126\201\133\203\223" /* シーン */) ^ 1) != 0) al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
    al::setNerve((al::LiveActor*)host, nextNerve);
    if (isEnd == 0) return;
    host->kill();
}

void ProductStateCourseSelectNrvLoadDemo::execute(al::NerveKeeper* a1)
{
    ((ProductStateCourseSelect*)a1->mHost)->exeLoadDemo();
}

void ProductStateCourseSelect::init()
{
    void* demoStageName = operator new(0x4C);
    if (demoStageName) func_0025590C((sead::FixedSafeString<64>*)demoStageName);
    mDemoStageName = (sead::FixedSafeString<64>*)demoStageName;
    mAudioKeeper = al::createAudioKeeper("ProductStateCourseSelect", 4);
    initNerve(&sProductStateCourseSelectNrvLoad, 0);
}

void ProductStateCourseSelect::appear()
{
    s32 serialIndex;
    CourseSelectReturnType returnType = mReturnType;
    mIsDead = false;
    switch (returnType) {
    case cCourseSelectReturnType_None:
        if (!isGameDataFlagOn("\203\111\201\133\203\166\203\152\203\223\203\117\216\300\215\163" /* オープニング実行 */)) {
            mStartType = cCourseSelectStartType_Opening;
        } else if (!isGameDataFlagOn("\203\130\203\171\203\126\203\203\203\213\223\171\212\307\217\157\214\273\203\201\203\142\203\132\201\133\203\127" /* スペシャル土管出現メッセージ */) && isGameDataFlagOn("\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117" /* ノーマルエンディング */)) {
            mStartType = cCourseSelectStartType_SpecialDokanMessage;
        }
        if (rp::isPlayerCharacterChanged()) {
            mProductSequence->mWipeHolder->tryCloseFadeWhite(0x19);
            al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvChangePlayer);
            goto L60;
        }
        break;
    case cCourseSelectReturnType_StageClear:
        mStartType = cCourseSelectStartType_StageClear;
        serialIndex = mStartParam->calcSerialIndex();
        if (isNextRoadOpen(serialIndex) || !rp::isCourseLuigiAppear(serialIndex)) {
            al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadStageClear);
            goto L60;
        }
        al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadDemo);
        goto L60;
    case cCourseSelectReturnType_MysteryBoxClear:
        mStartType = cCourseSelectStartType_MysteryBoxClear;
        break;
    case cCourseSelectReturnType_MysteryBoxMiss:
        mStartType = cCourseSelectStartType_MysteryBoxMiss;
        al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoadMiss);
        goto L60;
    case cCourseSelectReturnType_KinopioHouse:
        mStartType = cCourseSelectStartType_KinopioHouse;
        break;
    case cCourseSelectReturnType_DokanAppear:
        mStartType = cCourseSelectStartType_DokanAppear;
        break;
    default:
        break;
    }
    al::setNerve((al::LiveActor*)this, &sProductStateCourseSelectNrvLoad);
L60:;
    mReturnType = cCourseSelectReturnType_None;
}

void ProductStateCourseSelect::control()
{
    mStageClearInfo->updateNerve();
}

// For the soft reset.
void ProductStateCourseSelect::reset()
{
    kill();
    mReturnType = cCourseSelectReturnType_None;
    mStartType = cCourseSelectStartType_None;
    mStageClearInfo->reset();
    CounterMarioInfo* counterMarioInfo = mCounterMarioInfo;
    counterMarioInfo->kill();
    mMarioWipe->kill();
    mLuigiWipe->kill();
    al::tryPopSoundHeapLevel("\203\126\201\133\203\223" /* シーン */);
    al::tryPopSoundHeapLevel("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
}

ProductStateCourseSelect::ProductStateCourseSelect(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info)
{
    mProductSequence = productSequence;
    mReturnType = cCourseSelectReturnType_None;
    mDemoStageName = NULL;
    mStartParam = startParam;
    mScene = NULL;
    mDemoScene = NULL;
    mInitThread = NULL;
    mStageClearInfo = NULL;
    mCounterMarioInfo = NULL;
    mMarioWipe = NULL;
    mLuigiWipe = NULL;
    mAudioKeeper = NULL;
    mStartType = cCourseSelectStartType_None;
    mStageClearInfo = new StageClearInfo(info);
    mCounterMarioInfo = new CounterMarioInfo("\216\143\213\100\225\134\216\246" /* 残機表示 */, info);
    mMarioWipe = new DualWipe("\203\212\203\223\203\117\203\217\203\103\203\166" /* リングワイプ */, "WipeMario", "WipeRingD", info, 0);
    mLuigiWipe = new DualWipe("\203\212\203\223\203\117\203\217\203\103\203\166" /* リングワイプ */, "WipeLuigi", "WipeRingD", info, 0);
}

void CourseSelectStateStart::startDokanAppear()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvDokanAppear);
}

void CourseSelectStateStart::startStageClear()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvStageClear);
}

void CourseSelectStateStart::startChangePlayer()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvChangePlayer);
}

void CourseSelectStateStart::startKoopaRunaway()
{
    unk28 = 0;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvKoopaRunaway);
}

void CourseSelectStateStart::startMysteryBoxMiss()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvMysteryBoxMiss);
}

void CourseSelectStateStart::startKinopioHouse()
{
    unk28 = 1;
    if (!rp::isKinopioHousePresentTaken(mStartParam->calcSerialIndex())) {
        al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvKinopioHouse);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvKinopioHousePresent);
}

void CourseSelectStateStart::startMysteryBoxClear()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvMysteryBoxClear);
}

void CourseSelectStateStart::startDokanOut()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvDokanOut);
}

void CourseSelectStateStart::startOpening()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvOpening);
}

void CourseSelectStateStart::startWorldChange()
{
    unk28 = 0;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvWorldChange);
}

void CourseSelectStateStart::startSpecialDokanMessage()
{
    unk28 = 1;
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateStartNrvSpecialDokan);
}

bool rp::isPlayingBgm()
{
    return getSoundSystem()->mBgmPlayer->mLinePlayer->isPlaying();
}

void al::MemorySystem::freeCourseSelectHeap()
{
    {
        al::FileLoaderLock fileLoaderLock;
        sead::Heap* courseSelectResourceHeap = mCourseSelectResourceHeap;
        vcall<void>(courseSelectResourceHeap, 0xC);
        mCourseSelectResourceHeap = NULL;
        sead::Heap* courseSelectHeap = mCourseSelectHeap;
        vcall<void>(courseSelectHeap, 0xC);
        mCourseSelectHeap = NULL;
    }
    mGfxMemoryMgr->restoreVramPosition((al::GfxVramPosition*)field<s32>(this, 0x28));
    mGfxMemoryMgr->freeSceneHeap();
}

void al::GfxMemoryMgr::restoreVramPosition(al::GfxVramPosition* position)
{
    mVramAAddress = position->mVramAAddress;
    mVramBAddress = position->mVramBAddress;
    position->mVramAAddress = 0;
    position->mVramBAddress = 0;
    position->mIsSaved = false;
}

void rp::setPlayerCharacterLuigi(bool isLuigi)
{
    getGameDataHolder()->getCurrentFile()->mIsLuigi = isLuigi;
}

void al::destroyCourseSelectResource()
{
    al::removeResourceCategory("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    if ((al::isExistSoundResourceLevel("\203\126\201\133\203\223" /* シーン */) ^ 1) != 0) al::popSoundHeapLevel("\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* コースセレクト */);
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->freeCourseSelectHeap();
}

bool CourseSelectScene::isEndToTitle()
{
    return al::isNerve((al::LiveActor*)this, &sCourseSelectSceneNrvEndToTitle);
}

bool CourseSelectScene::isPlayerStageIn()
{
    s32 v2;
    CourseSelectStateExit* stateExit = mStateExit;
    if (!stateExit->mIsDead && stateExit->isPlayerStageIn()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool CourseSelectScene::isWorldJump()
{
    return al::isNerve((al::LiveActor*)mStateExit, &sCourseSelectStateExitNrvChangeWorld);
}

bool CourseSelectScene::isChangePlayer()
{
    return al::isNerve((al::LiveActor*)mStateExit, &sCourseSelectStateExitNrvChangePlayer);
}

bool CourseSelectScene::isEnterDokan()
{
    return al::isNerve((al::LiveActor*)mStateExit, &sCourseSelectStateExitNrvEnterDokan);
}

bool CourseSelectStateExit::isPlayerStageIn()
{
    s32 v3;
    if (al::isNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvEnterCourse) && al::isStep((al::IUseNerve*)this, 0x28)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

bool CourseSelectScene::isWorldChange()
{
    return al::isNerve((al::LiveActor*)mStateExit, &sCourseSelectStateExitNrvRunToWorld);
}

bool CourseSelectScene::isNextWorldAfterKoopa()
{
    return al::isNerve((al::LiveActor*)mStateExit, &sCourseSelectStateExitNrvRunToNextWorld);
}

void ProductStateCourseSelectNrvLoadStageClear::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->startLoadScene();
        host->mStageClearInfo->start();
    }
    if (!host->mInitThread->tryWaitDone() || !host->mStageClearInfo->isCountEnd()) return;
    host->mInitThread = NULL;
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvLoadEnd);
}

void ProductStateCourseSelectNrvLoadEnd::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    rp::drawMiiTextures(this, a1, 0, 0);
    host->mMarioWipe->tryStartOpen(-1);
    host->mLuigiWipe->tryStartOpen(-1);
    host->mProductSequence->mWipeHolder->startOpenAll();
    if (host->mStageClearInfo->isCountEnd()) host->mStageClearInfo->end();
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvPlay);
}

void ProductStateCourseSelectNrvLoadMiss::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->startLoadScene();
        CounterMarioInfo* counterMarioInfo = host->mCounterMarioInfo;
        counterMarioInfo->appear();
    }
    if (!host->mInitThread->tryWaitDone() || host->mCounterMarioInfo->mIsAlive) return;
    host->mInitThread = NULL;
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvLoadEnd);
}

void ProductStateCourseSelectNrvLoad::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ProductStageStartParam* startParam = host->mStartParam;
        rp::openWorld(startParam->getWorldIndex());
        host->startLoadScene();
        if (!host->mMarioWipe->isActive() && !host->mLuigiWipe->isActive()) host->mProductSequence->mWipeHolder->tryCloseFadeWhite(0x14);
    }
    if (!host->mInitThread->tryWaitDone() || !host->mProductSequence->mWipeHolder->isCloseEnd()) return;
    host->mInitThread = NULL;
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvLoadEnd);
}

void ProductStateCourseSelectNrvChangePlayer::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::removePlayerResourceAndSound();
        host->mProductSequence->mPlayerLoadThread->start();
    }
    if (!host->mProductSequence->mPlayerLoadThread->mIsDone) return;
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvLoad);
}
