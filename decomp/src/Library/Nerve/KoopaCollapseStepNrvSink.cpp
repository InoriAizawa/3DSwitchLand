#include "Library/Nerve/KoopaCollapseStepNrvSink.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KoopaCollapseStep.hpp"
#include "Types.hpp"

const char* KoopaCollapseStepNrvSink::getActionName()
{
    return "Sink";
}

void KoopaCollapseStepNrvSink::execute(al::NerveKeeper* nerveKeeper)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)nerveKeeper->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "Sink");
    f32* transY = &al::getTransPtr(host)->y;
    *transY -= 25.0f;
    if (!al::isGreaterStep(host, host->mSinkFrame)) return;
    host->kill();
}
