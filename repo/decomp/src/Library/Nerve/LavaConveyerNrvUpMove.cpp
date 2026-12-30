#include "Library/Nerve/LavaConveyerNrvUpMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "Types.hpp"

const char* LavaConveyerNrvUpMove::getActionName()
{
    return "UpMove";
}

void LavaConveyerNrvUpMove::execute(al::NerveKeeper* a1)
{
    LavaConveyer* host = (LavaConveyer*)a1->mHost;
    s32 v = host->updateMove();
    if (v == 2) {
        al::startNerveAction(host, "Move");
        return;
    }
    if (v != 1) return;
    al::startNerveAction(host, "DownMove");
}
