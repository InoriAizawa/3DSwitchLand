#include "Library/Nerve/ProductStateMysteryBoxNrvDestroy.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void WipeHolder::closeEndBox()
{
    mWipeBox->closeEnd();
}

void ProductStateMysteryBoxNrvDestroy::execute(al::NerveKeeper* a1)
{
    ProductStateMysteryBox* host = (ProductStateMysteryBox*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    if ((s32)host->mResult == (s32)&sProductStateMysteryBoxNrvEndClear) {
        host->mProductSequence->mWipeHolder->tryStartCloseBox();
        host->mAudioKeeper->startSeByName("SeSyStageWipeMysteryOut", 0);
    }
    if ((s32)host->mResult == (s32)&sProductStateMysteryBoxNrvEndMiss) host->mProductSequence->mWipeHolder->closeEndBox();
    StageScene* scene = host->mScene;
    if (scene) delete scene;
    host->mScene = NULL;
    rp::freeSceneHeap(true);
    al::setNerve((al::LiveActor*)host, (al::Nerve*)host->mResult);
    host->kill();
}
