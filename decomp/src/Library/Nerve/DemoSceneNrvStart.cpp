#include "Library/Nerve/DemoSceneNrvStart.hpp"

#include "Demo/DemoBase.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoSceneNrvPlay.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/DemoScene.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersWarpCube.hpp"

bool DemoBase::tryStartPuppet()
{
    DemoSceneObjHolder* sceneObjHolder = mSceneObjHolder;
    if (!sceneObjHolder) return true;
    return rp::tryStartDemoWithPuppet(sceneObjHolder);
}

void DemoSceneNrvStart::execute(al::NerveKeeper* a1)
{
    DemoScene* host = (DemoScene*)a1->mHost;
    DemoBase* demo = host->mDemo;
    if (!demo) {
        al::setNerve((al::LiveActor*)host, &sDemoSceneNrvPlay);
        return;
    }
    if (!demo->tryStartPuppet()) return;
    DemoBase* demo2 = host->mDemo;
    demo2->start();
    al::setNerve((al::LiveActor*)host, &sDemoSceneNrvPlay);
    al::startStageBgm("Stage");
    host->mCinemaFrame->startWait();
    host->mBlackBack->startWait();
}
