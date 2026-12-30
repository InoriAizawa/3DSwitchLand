#include "Demo/DemoLuigiRescue.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoLuigiRescueNrvCut.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void DemoLuigiRescue::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, -1, NULL, false);
    initNerve(&sDemoLuigiRescueNrvCut, 0);
}

void DemoLuigiRescue::start()
{
    DemoBase::start();
    al::setNerve((al::LiveActor*)this, &sDemoLuigiRescueNrvCut);
}

DemoLuigiRescue::DemoLuigiRescue(const char* stageName)
    : DemoBase(stageName)
{

}

void DemoLuigiRescueNrvCut::execute(al::NerveKeeper* a1)
{
    DemoLuigiRescue* host = (DemoLuigiRescue*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(0);
    if (!host->mSceneObjHolder->isCameraEnd(0)) return;
    host->end();
}
