#include "Library/Nerve/ProductStateCourseSelectNrvPlayWorldDemo.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateCourseSelectNrvDestroyDemo.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void ProductStateCourseSelectNrvPlayWorldDemo::execute(al::NerveKeeper* a1)
{
    ProductStateCourseSelect* host = (ProductStateCourseSelect*)a1->mHost;
    if (!al::isLessStep((al::IUseNerve*)host, 0x1E)) {
        if (al::isStep((al::IUseNerve*)host, 0x1E)) {
            host->mProductSequence->mWipeHolder->tryStartOpenCurtain();
            host->mProductSequence->mCurrentScene = host->mDemoScene;
            DemoScene* demoScene = host->mDemoScene;
            demoScene->appear();
        }
        DemoScene* demoScene2 = host->mDemoScene;
        demoScene2->movement();
        if (!host->mDemoScene->mIsAlive) {
            rp::onGameDataFlag(al::toCString(*host->mDemoStageName));
            rp::requestCaptureScreen(host->mProductSequence);
            al::setNerve((al::LiveActor*)host, &sProductStateCourseSelectNrvDestroyDemo);
        }
    }
}
