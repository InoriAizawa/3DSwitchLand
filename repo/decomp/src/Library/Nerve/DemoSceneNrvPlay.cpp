#include "Library/Nerve/DemoSceneNrvPlay.hpp"

#include "Demo/DemoBase.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/DemoScene.hpp"

void DemoSceneNrvPlay::execute(al::NerveKeeper* a1)
{
    DemoScene* host = (DemoScene*)a1->mHost;
    DemoBase* demo = host->mDemo;
    if (!demo || !demo->update()) return;
    al::stopAllBgm(0xA);
    host->kill();
}
