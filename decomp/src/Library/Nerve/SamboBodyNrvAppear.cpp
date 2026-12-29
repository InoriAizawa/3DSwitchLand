#include "Library/Nerve/SamboBodyNrvAppear.hpp"

#include "Enemy/SamboBody.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SamboBodyNrvAppear::execute(al::NerveKeeper* a1)
{
    SamboBody* host = (SamboBody*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Appear");
}
