#include "Library/Nerve/KinopioHouseSceneNrvGoBackTitle.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHouseScene.hpp"

void KinopioHouseSceneNrvGoBackTitle::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    host->kill();
}
