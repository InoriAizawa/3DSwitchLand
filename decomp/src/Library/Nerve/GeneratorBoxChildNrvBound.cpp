#include "Library/Nerve/GeneratorBoxChildNrvBound.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorBoxChildNrvTimeUp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GeneratorBox.hpp"
#include "MapObj/GeneratorBoxChild.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void GeneratorBoxChildNrvBound::execute(al::NerveKeeper* a1)
{
    GeneratorBoxChildNrvTimeUp* generatorBoxChildNrvTimeUp;
    GeneratorBoxChild* host = (GeneratorBoxChild*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Bound");
    if (!al::isActionEnd(host)) return;
    if (host->mParent->isInHurry()) {
        generatorBoxChildNrvTimeUp = &sGeneratorBoxChildNrvTimeUp;
    } else {
        generatorBoxChildNrvTimeUp = (GeneratorBoxChildNrvTimeUp*)&sGeneratorBoxChildNrvWait;
    }
    al::setNerve(host, generatorBoxChildNrvTimeUp);
}
