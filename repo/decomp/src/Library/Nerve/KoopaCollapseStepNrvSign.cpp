#include "Library/Nerve/KoopaCollapseStepNrvSign.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KoopaCollapseStep.hpp"

const char* KoopaCollapseStepNrvSign::getActionName()
{
    return "Sign";
}

void KoopaCollapseStepNrvSign::execute(al::NerveKeeper* nerveKeeper)
{
    KoopaCollapseStep* host = (KoopaCollapseStep*)nerveKeeper->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Sign");
}
