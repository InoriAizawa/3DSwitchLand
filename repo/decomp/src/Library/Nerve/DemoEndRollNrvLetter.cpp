#include "Library/Nerve/DemoEndRollNrvLetter.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/PhotoFlag.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoEndRollNrvCloseWipe.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Save/GameDataFlag.hpp"

void DemoEndRollNrvLetter::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::SimpleLayoutAppearWaitEnd* letter = host->mGuideButton;
        letter->kill();
        host->mSceneObjHolder->end();
        PhotoLayout* photo = host->mSceneObjHolder->mPhoto;
        photo->appear();
        rp::onPhotoFlag(host->mSceneObjHolder->mPhoto->mArchiveName);
        host->mAudioKeeper->startSeByName("SeSyDmEdLetterOpen", 0);
    }
    if (al::isStep((al::IUseNerve*)host, 2)) host->mBlackFade->kill();
    if (host->mSceneObjHolder->isPhotoEnableSkip()) {
        al::SimpleLayoutAppearWaitEnd* waitLetter = host->mGuideButton;
        if (!waitLetter->mIsAlive) waitLetter->appear();
    }
    host->tryShakePhoto();
    if (!host->mGuideButton->isWait() || !rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvCloseWipe);
}
