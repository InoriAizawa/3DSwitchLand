#include "Library/Nerve/LavaConveyerNrvMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "Types.hpp"

const char* LavaConveyerNrvMove::getActionName()
{
    return "Move";
}

void LavaConveyerNrvMove::execute(al::NerveKeeper* a1)
{
    LavaConveyer* host = (LavaConveyer*)a1->mHost;
    s32 v = host->updateMove();
    if (v == 0) {
        al::startNerveAction(host, "UpMove");
        return;
    }
    if (v != 1) return;
    al::startNerveAction(host, "DownMove");
}
