#include "Library/Nerve/LavaConveyerNrvDownMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "Types.hpp"

const char* LavaConveyerNrvDownMove::getActionName()
{
    return "DownMove";
}

void LavaConveyerNrvDownMove::execute(al::NerveKeeper* a1)
{
    LavaConveyer* host = (LavaConveyer*)a1->mHost;
    s32 v = host->updateMove();
    if (v == 0) {
        al::startNerveAction(host, "UpMove");
        return;
    }
    if (v != 2) return;
    al::startNerveAction(host, "Move");
}
