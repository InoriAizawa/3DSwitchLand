#include "Library/Nerve/FugumannenGeneratorNrvWait.hpp"

#include "Enemy/Fugumannen.hpp"
#include "Enemy/FugumannenGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvGenerate.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FugumannenGeneratorNrvWait::execute(al::NerveKeeper* a1)
{
    FugumannenGenerator* host = (FugumannenGenerator*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mGenerateInterval)) return;
    al::setNerve(host, &sFugumannenGeneratorNrvGenerate);
}
