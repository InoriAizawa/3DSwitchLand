#include "Demo/DemoEndRoll.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoEndRollFlyController.hpp"
#include "Demo/DemoEndRollFlyControllerUpdate.hpp"
#include "Demo/DemoEndRollPhoto.hpp"
#include "Demo/DemoPlayer.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DemoEndRollFlyControllerNrvEnd.hpp"
#include "Library/Nerve/DemoEndRollFlyControllerNrvReturn.hpp"
#include "Library/Nerve/DemoEndRollNrvDemoA.hpp"
#include "Library/Nerve/DemoEndRollNrvDemoB.hpp"
#include "Library/Nerve/DemoEndRollNrvDemoC.hpp"
#include "Library/Nerve/DemoEndRollNrvFin.hpp"
#include "Library/Nerve/DemoEndRollNrvPrepare.hpp"
#include "Library/Nerve/DemoEndRollNrvWaitFlyEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmDirectorNrvStop.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Math/Vector.hpp"
#include "Npc/PeachForEndRoll.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void DemoEndRollFlyController::startReturn(s32 time)
{
    mReturnTime = time;
    al::setNerve((al::LiveActor*)this, &sDemoEndRollFlyControllerNrvReturn);
}

void DemoEndRollFlyController::updateTrans()
{
    sead::Vector3f newTrans;
    sead::Vector3f vector;
    mOffset.setAdd(mOffset, mVelocity);
    f32 x5 = mOffset.x;
    f32 x6 = x5 > -750.0f ? x5 : -750.0f;
    mOffset.x = x6;
    f32 y = mOffset.y;
    if (x6 > 250.0f) x6 = 250.0f;
    f32 x7 = y > -250.0f ? y : -250.0f;
    mOffset.x = x6;
    mOffset.y = x7;
    if (x7 > 250.0f) x7 = 250.0f;
    mOffset.y = x7;
    vector.setAdd(mStartTrans, mOffset);
    newTrans = vector;
    al::setTrans(mPlayer, newTrans);
}

void DemoEndRollFlyController::startMove(al::LiveActor* player, al::LiveActor* peach)
{
    mPlayer = player;
    mPeach = peach;
    sead::Vector3f* trans = &al::getTrans(player);
    f32 x = trans->x;
    f32 y = trans->y;
    mStartTrans.z = trans->z;
    mStartTrans.x = x;
    mStartTrans.y = y;
    mOffset = *&sead::Vector3f::zero;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mVelocity.z = sead::Vector3f::zero.z;
    mVelocity.x = x2;
    mVelocity.y = y2;
    al::setNerve((al::LiveActor*)this, &sDemoEndRollFlyControllerNrvMove);
}

const char* rp::getCompletePhotoName()
{
    return sPhotoLayoutNames[11];
}

void DemoEndRoll::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, 0, NULL, true);
    PeachForEndRoll* peach = new PeachForEndRoll("\203\107\203\223\203\150\203\215\201\133\203\213\227\160\203\163\201\133\203\140" /* エンドロール用ピーチ */);
    mPeach = peach;
    al::initCreateActorWithPlacementInfo((al::LiveActor*)peach, info);
    mFlyController = new DemoEndRollFlyController();
    StaffRollLayoutHolder* staffRoll = new StaffRollLayoutHolder("\203\130\203\136\203\142\203\164\203\215\201\133\203\213\203\214\203\103\203\101\203\105\203\147\225\333\216\235" /* スタッフロールレイアウト保持 */);
    mStaffRoll = staffRoll;
    al::initCreateActorWithPlacementInfo((al::LiveActor*)staffRoll, info);
    al::SimpleLayoutAppearWaitEnd* guideButton = new al::SimpleLayoutAppearWaitEnd("\214\210\222\350A\203\173\203\136\203\223" /* 決定Aボタン */, "GuideAButton", *info.mLayoutInitInfo, NULL);
    mGuideButton = guideButton;
    vcall<void>(guideButton, 0x8);
    mAudioKeeper = al::createAudioKeeper("EndRoll", 4);
    if (al::isEqualString(mStageName, "DemoEndRollCompleteStage")) {
        void* p6 = operator new(0x48);
        void* p7 = p6;
        if (p7) {
            const char* photoName = rp::getCompletePhotoName();
            new (p7) PhotoLayout("\203\122\203\223\203\166\203\212\201\133\203\147\216\312\220\136" /* コンプリート写真 */, photoName, *info.mLayoutInitInfo, NULL);
            p6 = p7;
        }
        mCompletePhoto = (PhotoLayout*)p6;
    }
    mWhiteFade = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", *info.mLayoutInitInfo, 0);
    mBlackFade = new DualWipe("\215\225\203\164\203\106\201\133\203\150" /* 黒フェード */, "WipeFadeBlack", "WipeFadeBlackD", *info.mLayoutInitInfo, 0);
    initNerve(&sDemoEndRollNrvPrepare, 0);
}

void DemoEndRoll::start()
{
    DemoBase::start();
    PeachForEndRoll* peach = mPeach;
    peach->appear();
    al::setNerve((al::LiveActor*)this, &sDemoEndRollNrvPrepare);
    mWhiteFade->closeEnd();
}

void DemoEndRoll::control()
{

}

DemoEndRoll::DemoEndRoll(const char* stageName)
    : DemoBase(stageName)
{
    mPeach = NULL;
    mFlyController = NULL;
    mStaffRoll = NULL;
    mWhiteFade = NULL;
    mBlackFade = NULL;
    mGuideButton = NULL;
    mCompletePhoto = NULL;
    mAudioKeeper = NULL;
}

void PeachForEndRoll::setParentMtx(sead::Matrix34f* parentMtx)
{
    mMtxConnector->init(parentMtx);
}

void al::BgmLineDirector::stopAll(s32 fadeFrames)
{
    mStageLine->stop(fadeFrames, false);
    mMiniGameLine->stop(fadeFrames, false);
    mMiniGameLine->mIsActive = false;
    mStarLine->stop(fadeFrames, false);
    mStarLine->mIsActive = false;
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(fadeFrames, false);
    mFanfareLine->mIsActive = false;
    mNoteObjLine->stop(fadeFrames, false);
    mNoteObjLine->mIsActive = false;
}

void al::BgmLineDirector::pauseAll()
{
    mStageLine->pause(0x1E);
    mMiniGameLine->pause(0x1E);
    mStarLine->pause(0x1E);
    mNoteObjLine->pause(0x1E);
}

void al::prepareStageBgm(const char* kind)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->prepareStageLine(kind);
}

void al::pauseAllBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->pauseAll();
}

void al::stopAllBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    al::BgmDirector* bgmDirector = sceneAudio->mBgmDirector;
    bgmDirector->mLineDirector->stopAll(fadeFrames);
    al::setNerve((al::LiveActor*)bgmDirector, &sBgmDirectorNrvStop);
}

bool al::isPreparedStageBgm()
{
    return al::getSceneAudio()->mBgmDirector->mLineDirector->isPreparedStageLine();
}

void al::startPreparedStageBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->startPreparedStageLine();
}

void al::BgmLinePlayer::startPrepared()
{
    nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
    if (sound) sound->startPrepared();
    mIsPrepared = false;
    applyParam();
}

void al::BgmLineDirector::prepareStageLine(const char* kind)
{
    mStageLine->prepare(kind);
}

void al::BgmLineDirector::startPreparedStageLine()
{
    mStageLine->mPlayer->startPrepared();
}

bool DemoEndRollFlyController::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sDemoEndRollFlyControllerNrvEnd);
}

al::LiveActor* DemoSceneObjHolder::getPlayerActor()
{
    DemoPlayer* player = mPlayer;
    if (!player) return (al::LiveActor*)player;
    return player->getActor();
}

bool al::BgmLineDirector::isPreparedStageLine()
{
    return mStageLine->mPlayer->isPrepared();
}

void DemoEndRollNrvDemoA::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::startPreparedStageBgm();
        host->mSceneObjHolder->startCut(0);
        host->mSceneObjHolder->setPlayerFigure(0);
        al::tryStartAction(host->mPeach, "DemoEndRollA");
        host->mWhiteFade->startOpen(-1);
    }
    if (al::isStep((al::IUseNerve*)host, 0xD2)) host->mSceneObjHolder->setPlayerFigure(3);
    if (!host->mSceneObjHolder->isPlayerCutEnd()) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvDemoB);
}

void DemoEndRollNrvDemoB::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mSceneObjHolder->startCut(1);
        sead::Matrix34f* matrix34f = al::getJointMtxPtr(host->mSceneObjHolder->getPlayerActor(), "Spine");
        host->mPeach->setParentMtx(matrix34f);
        al::tryStartAction(host->mPeach, "DemoEndRollB");
        al::LiveActor* playerActor2 = host->mSceneObjHolder->getPlayerActor();
        host->mFlyController->startMove(playerActor2, host->mPeach);
        StaffRollLayoutHolder* staffRoll = host->mStaffRoll;
        staffRoll->appear();
    }
    host->mFlyController->updateNerve();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x659)) return;
    host->mFlyController->startReturn(0x3C);
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvWaitFlyEnd);
}

void DemoEndRollNrvDemoC::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mSceneObjHolder->startCut(2);
        al::tryStartAction(host->mPeach, "DemoEndRollC");
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xF0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvFin);
}

void DemoEndRollNrvWaitFlyEnd::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    host->mFlyController->updateNerve();
    if (!host->mFlyController->isEnd()) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvDemoC);
}

void DemoEndRollNrvPrepare::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::prepareStageBgm("Stage");
    if (!al::isPreparedStageBgm()) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvDemoA);
}
