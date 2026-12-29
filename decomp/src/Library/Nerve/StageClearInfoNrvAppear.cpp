#include "Library/Nerve/StageClearInfoNrvAppear.hpp"

#include "Layout/StageClearInfo.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void StageClearInfoNrvAppear::execute(al::NerveKeeper* a1)
{
    ((StageClearInfo*)a1->mHost)->exeAppear();
}
