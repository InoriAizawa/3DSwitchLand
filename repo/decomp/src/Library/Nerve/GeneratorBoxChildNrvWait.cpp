#include "Library/Nerve/GeneratorBoxChildNrvWait.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GeneratorBoxChild.hpp"

void GeneratorBoxChildNrvWait::execute(al::NerveKeeper* a1)
{
    GeneratorBoxChild* host = (GeneratorBoxChild*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}
