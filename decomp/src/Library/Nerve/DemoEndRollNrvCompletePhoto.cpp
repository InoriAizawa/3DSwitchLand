#include "Library/Nerve/DemoEndRollNrvCompletePhoto.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/PhotoFlag.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Controller/PadShaken.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoEndRollNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Save/GameDataFlag.hpp"

bool DemoEndRoll::tryStartPhotoMovement(PhotoLayout* photo)
{
    if (!photo->mIsStopMovement || !al::isPadShaken(0, 0.4f)) return false;
    photo->mIsStopMovement = false;
    return true;
}

void DemoEndRollNrvCompletePhoto::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::SimpleLayoutAppearWaitEnd* guideButton = host->mGuideButton;
        guideButton->kill();
        PhotoLayout* photoLayout = host->mCompletePhoto;
        photoLayout->appear();
        rp::onPhotoFlag(host->mCompletePhoto->mArchiveName);
        host->mAudioKeeper->startSeByName("SeSyDmEdCmpLetterOpen", 0);
    }
    if (al::isStep((al::IUseNerve*)host, 2)) host->mBlackFade->kill();
    if (host->mCompletePhoto->isEnableSkip()) {
        al::SimpleLayoutAppearWaitEnd* guideButton2 = host->mGuideButton;
        if (!guideButton2->mIsAlive) guideButton2->appear();
    }
    host->tryStartPhotoMovement(host->mCompletePhoto);
    if (!host->mGuideButton->isWait() || !rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvEnd);
}
