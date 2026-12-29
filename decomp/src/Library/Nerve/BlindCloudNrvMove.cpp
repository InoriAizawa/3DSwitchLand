#include "Library/Nerve/BlindCloudNrvMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlindCloud.hpp"

void BlindCloudNrvMove::execute(al::NerveKeeper* a1)
{
    ((BlindCloud*)a1->mHost)->exeMove();
}

const char* BlindCloudNrvMove::getActionName()
{
    return "Move";
}
