#include "System/GameSystemNrvRun.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sequence/SequenceTypes.hpp"
#include "System/GameSystem.hpp"

void GameSystemNrvRun::execute(al::NerveKeeper* a1)
{
    al::Sequence* sequence = ((GameSystem*)a1->mHost)->mSequence;
    if (!sequence) return;
    sequence->update();
}
