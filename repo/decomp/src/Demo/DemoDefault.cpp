#include "Demo/DemoDefault.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoDefaultNrvCut1.hpp"
#include "Library/Nerve/DemoDefaultNrvCut2.hpp"
#include "Library/Nerve/DemoDefaultNrvCut3.hpp"
#include "Library/Nerve/DemoDefaultNrvCut4.hpp"
#include "Library/Nerve/DemoDefaultNrvCut5.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/WorldOpen.hpp"
#include "Types.hpp"

void DemoDefault::init(const al::ActorInitInfo& info)
{
    initSceneObjHolder(mStageName, info, -1, NULL, false);
    initNerve(&sDemoDefaultNrvCut1, 0);
}

void DemoDefault::start()
{
    DemoBase::start();
    al::setNerve((al::LiveActor*)this, &sDemoDefaultNrvCut1);
}

DemoDefault::DemoDefault(const char* stageName)
    : DemoBase(stageName)
{

}

void DemoDefaultNrvCut1::execute(al::NerveKeeper* a1)
{
    DemoDefault* host = (DemoDefault*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(0);
    if ((host->mSceneObjHolder->isExistPlayer() && host->mSceneObjHolder->isPlayerCutEnd()) || (host->mSceneObjHolder->isExistCamera() && host->mSceneObjHolder->isCameraEnd(0))) {
        host->mSceneObjHolder->endCamera();
        al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut1);
        return;
    }
    if (!al::isPadTriggerA(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut2);
}

void DemoDefaultNrvCut2::execute(al::NerveKeeper* a1)
{
    DemoDefault* host = (DemoDefault*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(1);
    if ((host->mSceneObjHolder->isExistPlayer() && host->mSceneObjHolder->isPlayerCutEnd()) || (host->mSceneObjHolder->isExistCamera() && host->mSceneObjHolder->isCameraEnd(1))) {
        host->mSceneObjHolder->endCamera();
        al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut2);
        return;
    }
    if (!al::isPadTriggerA(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut3);
}

void DemoDefaultNrvCut3::execute(al::NerveKeeper* a1)
{
    DemoDefault* host = (DemoDefault*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(2);
    if ((host->mSceneObjHolder->isExistPlayer() && host->mSceneObjHolder->isPlayerCutEnd()) || (host->mSceneObjHolder->isExistCamera() && host->mSceneObjHolder->isCameraEnd(2))) {
        host->mSceneObjHolder->endCamera();
        al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut3);
        return;
    }
    if (!al::isPadTriggerA(0)) return;
    al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut4);
}

void DemoDefaultNrvCut4::execute(al::NerveKeeper* a1)
{
    DemoDefault* host = (DemoDefault*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mSceneObjHolder->startCut(3);
    if ((host->mSceneObjHolder->isExistPlayer() && host->mSceneObjHolder->isPlayerCutEnd()) || (host->mSceneObjHolder->isExistCamera() && host->mSceneObjHolder->isCameraEnd(3))) {
        host->mSceneObjHolder->endCamera();
        al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut4);
        return;
    }
    if (!al::isPadTriggerA(0)) return;
    if (host->mSceneObjHolder->mPhoto) {
        al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut5);
        return;
    }
    host->mSceneObjHolder->endCamera();
    al::setNerve((al::LiveActor*)host, &sDemoDefaultNrvCut1);
}
