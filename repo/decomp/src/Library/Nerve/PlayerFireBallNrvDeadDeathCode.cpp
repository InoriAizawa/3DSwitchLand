#include "Library/Nerve/PlayerFireBallNrvDeadDeathCode.hpp"

#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerFireBall.hpp"

const char* PlayerFireBallNrvDeadDeathCode::getActionName()
{
    return "DeadDeathCode";
}

void PlayerFireBallNrvDeadDeathCode::execute(al::NerveKeeper* a1)
{
    PlayerFireBall* host = (PlayerFireBall*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->kill();
}
