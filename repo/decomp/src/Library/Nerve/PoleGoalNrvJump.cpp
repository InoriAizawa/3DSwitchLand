#include "Library/Nerve/PoleGoalNrvJump.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PoleGoal.hpp"

void PoleGoalNrvJump::execute(al::NerveKeeper* a1)
{
    ((PoleGoal*)a1->mHost)->exeJump();
}
