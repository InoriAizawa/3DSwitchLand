#include "Library/Nerve/ProductStateCourseSelectNrvPlayDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvDestroyDemo.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void ProductStateCourseSelectNrvPlayDemo::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->mWipeHolder->tryStartOpenCurtain();
        host->mProductSequence->mCurrentScene = host->mDemoScene;
        DemoScene* demoScene = host->mDemoScene;
        demoScene->appear();
    }
    DemoScene* demoScene2 = host->mDemoScene;
    demoScene2->movement();
    if (host->mDemoScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvDestroyDemo);
}
