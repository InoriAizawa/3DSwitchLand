#include "Library/Nerve/ProductStateCourseSelectNrvDestroyDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateCourseSelectSoftReset.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateCourseSelectNrvDestroyDemo::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    DemoScene* demoScene = host->mDemoScene;
    if (demoScene) delete demoScene;
    host->mDemoScene = NULL;
    sead::assignString(host->mDemoStageName, (const char*)data_003AE194);
    rp::freeSceneHeap(true);
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvLoad);
}
