#include "Library/Nerve/PlayerFireBallNrvDead.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Types.hpp"

const char* PlayerFireBallNrvDead::getActionName()
{
    return "Dead";
}

void PlayerFireBallNrvDead::execute(al::NerveKeeper* a1)
{
    PlayerFireBall* host = (PlayerFireBall*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SePmFireVanish");
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "Disappear", NULL);
        host->kill();
    }
}
