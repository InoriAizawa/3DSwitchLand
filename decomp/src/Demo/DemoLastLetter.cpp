#include "Demo/DemoLastLetter.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/PhotoFlag.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DemoLastLetterNrvCut.hpp"
#include "Library/Nerve/DemoLastLetterNrvEnd.hpp"
#include "Library/Nerve/DemoLastLetterNrvPhoto.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void DemoLastLetter::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, -1, NULL, false);
    al::SimpleLayoutAppearWaitEnd* guideAButton = new al::SimpleLayoutAppearWaitEnd("\214\210\222\350A\203\173\203\136\203\223" /* 決定Aボタン */, "GuideAButton", *info.mLayoutInitInfo, NULL);
    mGuideAButton = guideAButton;
    vcall<void>(guideAButton, 0x8);
    mWipeFadeBlack = new al::WipeSimple("\215\225\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* 黒フェード(上画面) */, "WipeFadeBlack", *info.mLayoutInitInfo, NULL);
    mWipeRing = new al::WipeSimple("\203\212\203\223\203\117\203\217\203\103\203\166(\217\343\211\346\226\312)" /* リングワイプ(上画面) */, "WipeRing", *info.mLayoutInitInfo, NULL);
    initNerve(&sDemoLastLetterNrvCut, 0);
    mAudioKeeper = al::createAudioKeeper("ProductStateStage", 4);
}

void DemoLastLetter::start()
{
    DemoBase::start();
    al::setNerve((al::LiveActor*)this, &sDemoLastLetterNrvCut);
    mWipeFadeBlack->startWait();
}

void DemoLastLetter::control()
{

}

DemoLastLetter::DemoLastLetter(const char* stageName)
    : DemoBase(stageName)
{
    mGuideAButton = NULL;
    mWipeFadeBlack = NULL;
    mWipeRing = NULL;
    mAudioKeeper = NULL;
}

void DemoLastLetterNrvPhoto::execute(al::NerveKeeper* a1)
{
    DemoLastLetter* host = (DemoLastLetter*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::SimpleLayoutAppearWaitEnd* guideAButton = host->mGuideAButton;
        guideAButton->kill();
        PhotoLayout* photo = host->mSceneObjHolder->mPhoto;
        photo->appear();
        rp::onPhotoFlag(host->mSceneObjHolder->mPhoto->mArchiveName);
        rp::stopBgm(0x1E);
    }
    if (host->mSceneObjHolder->isPhotoEnableSkip()) {
        al::SimpleLayoutAppearWaitEnd* guideAButton2 = host->mGuideAButton;
        if (!guideAButton2->mIsAlive) guideAButton2->appear();
    }
    host->tryShakePhoto();
    if (host->mGuideAButton->isWait() && rp::isPadTriggerDecide(0)) {
        al::IUseAudioKeeper* guideAButton3 = (al::IUseAudioKeeper*)(void*)host->mGuideAButton;
        if (guideAButton3) guideAButton3 = (al::IUseAudioKeeper*)((u8*)guideAButton3 + 0x4);
        al::startSeByName(guideAButton3, "SeSyConfirmNext");
        al::setNerve((al::LiveActor*)host, &sDemoLastLetterNrvEnd);
    }
}

void DemoLastLetterNrvEnd::execute(al::NerveKeeper* a1)
{
    DemoLastLetter* host = (DemoLastLetter*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->endPhoto();
    if (al::isStep((al::IUseNerve*)host, 0xA)) {
        host->mWipeRing->startClose(0x23);
        host->mAudioKeeper->startSeByName("SeSyDmLgLetterLuigiWipeOut", 0);
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x87)) return;
    host->end();
}

void DemoLastLetterNrvCut::execute(al::NerveKeeper* a1)
{
    DemoLastLetter* host = (DemoLastLetter*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mWipeFadeBlack->startOpen(-1);
        host->mSceneObjHolder->startCut(0);
    }
    if (!host->mSceneObjHolder->isCameraEnd(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoLastLetterNrvPhoto);
}
