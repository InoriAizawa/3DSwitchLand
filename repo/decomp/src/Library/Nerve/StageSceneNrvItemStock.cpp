#include "Library/Nerve/StageSceneNrvItemStock.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvItemStock::execute(al::NerveKeeper* a1)
{
    ((StageScene*)a1->mHost)->exeItemStock();
}
