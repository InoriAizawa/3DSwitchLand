#include "Library/Nerve/LiftGeyserStepNrvFall.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/LiftGeyserStep.hpp"

void LiftGeyserStepNrvFall::execute(al::NerveKeeper* a1)
{
    ((LiftGeyserStep*)a1->mHost)->exeFall();
}

const char* LiftGeyserStepNrvFall::vf08()
{
    return "Fall";
}
