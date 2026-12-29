#include "Library/Nerve/PlayerFireBallNrvDeadNoEffect.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerFireBall.hpp"

const char* PlayerFireBallNrvDeadNoEffect::getActionName()
{
    return "DeadNoEffect";
}

void PlayerFireBallNrvDeadNoEffect::execute(al::NerveKeeper* a1)
{
    PlayerFireBall* host = (PlayerFireBall*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SePmFireVanish");
        host->kill();
    }
}
