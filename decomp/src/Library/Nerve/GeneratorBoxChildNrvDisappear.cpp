#include "Library/Nerve/GeneratorBoxChildNrvDisappear.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GeneratorBoxChild.hpp"

void GeneratorBoxChildNrvDisappear::execute(al::NerveKeeper* a1)
{
    GeneratorBoxChild* host = (GeneratorBoxChild*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "DisAppear");
    if (!al::isActionEnd(host)) return;
    host->kill();
}
