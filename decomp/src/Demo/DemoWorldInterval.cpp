#include "Demo/DemoWorldInterval.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/PhotoFlag.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DemoWorldIntervalNrvDemo.hpp"
#include "Library/Nerve/DemoWorldIntervalNrvDemo2nd.hpp"
#include "Library/Nerve/DemoWorldIntervalNrvEnd.hpp"
#include "Library/Nerve/DemoWorldIntervalNrvPhoto.hpp"
#include "Library/Nerve/DemoWorldIntervalNrvPhotoEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void DemoWorldInterval::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, -1, NULL, false);
    al::SimpleLayoutAppearWaitEnd* guideButton = new al::SimpleLayoutAppearWaitEnd("\214\210\222\350A\203\173\203\136\203\223" /* 決定Aボタン */, "GuideAButton", *info.mLayoutInitInfo, NULL);
    mGuideButton = guideButton;
    vcall<void>(guideButton, 0x8);
    mBlackFade = new DualWipe("\215\225\203\164\203\106\201\133\203\150" /* 黒フェード */, "WipeFadeBlack", "WipeFadeBlackD", *info.mLayoutInitInfo, 0);
    mWhiteFade = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", *info.mLayoutInitInfo, 0);
    initNerve(&sDemoWorldIntervalNrvDemo, 0);
}

void DemoWorldInterval::start()
{
    DemoBase::start();
    al::setNerve((al::LiveActor*)this, &sDemoWorldIntervalNrvDemo);
    if (!mIsSpecial) {
        mWhiteFade->closeEnd();
        return;
    }
    mBlackFade->closeEnd();
}

void DemoWorldInterval::control()
{

}

DemoWorldInterval::DemoWorldInterval(const char* stageName)
    : DemoBase(stageName)
{
    mGuideButton = NULL;
    mBlackFade = NULL;
    mWhiteFade = NULL;
    mIsRestoreBgmLate = false;
    mIsSpecial = false;
    if (al::isEqualString(stageName, "DemoWorldInterval03Stage") || al::isEqualString(stageName, "DemoWorldInterval05Stage")) mIsRestoreBgmLate = true;
    if (al::isEqualString(stageName, "DemoWorldIntervalSpecialStage")) mIsSpecial = true;
}

void DemoWorldIntervalNrvDemo::execute(al::NerveKeeper* a1)
{
    DemoWorldInterval* host = (DemoWorldInterval*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        if (!host->mIsSpecial) {
            host->mWhiteFade->startOpen(-1);
        } else {
            host->mBlackFade->startOpen(-1);
        }
        host->mSceneObjHolder->startCut(0);
    }
    if (!host->mSceneObjHolder->isPlayerCutEnd()) return;
    if (!host->mSceneObjHolder->mPhoto) {
        al::setNerve((al::LiveActor*)host, &sDemoWorldIntervalNrvDemo2nd);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sDemoWorldIntervalNrvPhoto);
}

void DemoWorldIntervalNrvDemo2nd::execute(al::NerveKeeper* a1)
{
    DemoWorldInterval* host = (DemoWorldInterval*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(1);
    if (!host->mSceneObjHolder->isPlayerCutEnd()) return;
    al::setNerve((al::LiveActor*)host, &sDemoWorldIntervalNrvEnd);
}

void DemoWorldIntervalNrvPhoto::execute(al::NerveKeeper* a1)
{
    DemoWorldInterval* host = (DemoWorldInterval*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::SimpleLayoutAppearWaitEnd* guideButton = host->mGuideButton;
        guideButton->kill();
        PhotoLayout* photo = host->mSceneObjHolder->mPhoto;
        photo->appear();
        rp::onPhotoFlag(host->mSceneObjHolder->mPhoto->mArchiveName);
        rp::changeBgmVolume(4, 0x14);
    }
    if (host->mSceneObjHolder->isPhotoEnableSkip()) {
        al::SimpleLayoutAppearWaitEnd* guideButton2 = host->mGuideButton;
        if (!guideButton2->mIsAlive) guideButton2->appear();
    }
    host->tryShakePhoto();
    if (!host->mGuideButton->isWait() || !rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoWorldIntervalNrvPhotoEnd);
}

void DemoWorldIntervalNrvEnd::execute(al::NerveKeeper* a1)
{
    DemoWorldInterval* host = (DemoWorldInterval*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mWhiteFade->startClose(0x2D);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x4B)) return;
    host->end();
}

void DemoWorldIntervalNrvPhotoEnd::execute(al::NerveKeeper* a1)
{
    DemoWorldInterval* host = (DemoWorldInterval*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mSceneObjHolder->startCut(1);
        host->mSceneObjHolder->mPhoto->startEnd();
        if (!host->mIsRestoreBgmLate) rp::changeBgmVolume(0, 0xF);
        host->mGuideButton->end();
    }
    if (al::isStep((al::IUseNerve*)host, 5) && host->mIsRestoreBgmLate) rp::changeBgmVolume(0, 0x41);
    if (host->mSceneObjHolder->mPhoto->mIsAlive || !host->mSceneObjHolder->isPlayerCutEnd()) return;
    al::setNerve((al::LiveActor*)host, &sDemoWorldIntervalNrvEnd);
}
