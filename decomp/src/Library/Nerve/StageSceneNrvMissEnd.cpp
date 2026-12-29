#include "Library/Nerve/StageSceneNrvMissEnd.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvMissEnd::execute(al::NerveKeeper* a1)
{
    ((StageScene*)a1->mHost)->exeMissEnd();
}
