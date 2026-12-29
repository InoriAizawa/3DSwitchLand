#include "Library/Nerve/KinopioHouseSceneNrvGoBackCourseSelect.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHouseScene.hpp"

void KinopioHouseSceneNrvGoBackCourseSelect::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    host->kill();
}
