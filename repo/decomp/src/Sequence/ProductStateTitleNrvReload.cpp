#include "Sequence/ProductStateTitleNrvReload.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateTitleNrvLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Types.hpp"

void ProductStateTitleNrvReload::execute(al::NerveKeeper* a1)
{
    ProductStateTitle* host = (ProductStateTitle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    TitleScene* titleScene = host->mTitleScene;
    if (titleScene) delete titleScene;
    host->mTitleScene = NULL;
    rp::freeSceneHeap(false);
    rp::setInTitle(false);
    al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvLoad);
}
