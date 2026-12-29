#include "Demo/DemoOpening.hpp"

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
#include "Library/Nerve/DemoOpeningNrvCut1.hpp"
#include "Library/Nerve/DemoOpeningNrvCut2.hpp"
#include "Library/Nerve/DemoOpeningNrvCut3.hpp"
#include "Library/Nerve/DemoOpeningNrvEnd.hpp"
#include "Library/Nerve/DemoOpeningNrvPhoto.hpp"
#include "Library/Nerve/DemoOpeningNrvPhotoEnd.hpp"
#include "Library/Nerve/DemoOpeningNrvWipeClose.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void DemoOpening::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, 0, NULL, false);
    al::SimpleLayoutAppearWaitEnd* guideButton = new al::SimpleLayoutAppearWaitEnd("\214\210\222\350A\203\173\203\136\203\223" /* 決定Aボタン */, "GuideAButton", *info.mLayoutInitInfo, NULL);
    mGuideButton = guideButton;
    vcall<void>(guideButton, 0x8);
    mBlackFade = new DualWipe("\215\225\203\164\203\106\201\133\203\150" /* 黒フェード */, "WipeFadeBlack", "WipeFadeBlackD", *info.mLayoutInitInfo, 0);
    mWhiteFade = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", *info.mLayoutInitInfo, 0);
    initNerve(&sDemoOpeningNrvCut1, 0);
}

void DemoOpening::start()
{
    DemoBase::start();
    al::setNerve((al::LiveActor*)this, &sDemoOpeningNrvCut1);
    mBlackFade->closeEnd();
}

void DemoOpening::control()
{

}

DemoOpening::DemoOpening(const char* stageName)
    : DemoBase(stageName)
{
    mGuideButton = NULL;
    mBlackFade = NULL;
    mWhiteFade = NULL;
}

DemoSceneObjHolder* DemoBase::getSceneObjHolder()
{
    return mSceneObjHolder;
}

void DemoOpeningNrvCut2::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mBlackFade->startOpen(0x3C);
        host->mSceneObjHolder->startCut(1);
    }
    if (host->mSceneObjHolder->isPlayerCutEnd()) {
        if (!host->mSceneObjHolder->mPhoto) {
            al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvCut3);
        } else {
            al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvPhoto);
        }
    }
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x140)) return;
    host->getSceneObjHolder();
}

void DemoOpeningNrvCut3::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(2);
    if (al::isStep((al::IUseNerve*)host, 0xF)) startBgm("\203\111\201\133\203\166\203\152\203\223\203\117\217\305\202\350" /* オープニング焦り */);
    if (!host->mSceneObjHolder->isPlayerCutEnd()) return;
    al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvEnd);
}

void DemoOpeningNrvCut1::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mBlackFade->startOpen(0x3C);
        host->mSceneObjHolder->startCut(0);
    }
    if (!host->mSceneObjHolder->isCameraEnd(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvWipeClose);
}

void DemoOpeningNrvPhoto::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::SimpleLayoutAppearWaitEnd* guideButton = host->mGuideButton;
        guideButton->kill();
        PhotoLayout* photo = host->mSceneObjHolder->mPhoto;
        photo->appear();
        rp::onPhotoFlag(host->mSceneObjHolder->mPhoto->mArchiveName);
    }
    if (host->mSceneObjHolder->isPhotoEnableSkip()) {
        al::SimpleLayoutAppearWaitEnd* guideButton2 = host->mGuideButton;
        if (!guideButton2->mIsAlive) guideButton2->appear();
    }
    host->tryShakePhoto();
    if (!host->mGuideButton->isWait() || !rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvPhotoEnd);
}

void DemoOpeningNrvWipeClose::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mBlackFade->startClose(0x3C);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x78)) return;
    al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvCut2);
}

void DemoOpeningNrvEnd::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mWhiteFade->startClose(0x1E);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x3C)) return;
    host->end();
}

void DemoOpeningNrvPhotoEnd::execute(al::NerveKeeper* a1)
{
    DemoOpening* host = (DemoOpening*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mSceneObjHolder->mPhoto->startEnd();
        host->mGuideButton->end();
    }
    if (host->mSceneObjHolder->mPhoto->mIsAlive) return;
    al::setNerve((al::LiveActor*)host, &sDemoOpeningNrvCut3);
}
