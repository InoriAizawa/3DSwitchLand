#include "Library/Nerve/SaveDataAccessSequenceNrvLoad.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccessSequence.hpp"

void SaveDataAccessSequenceNrvLoad::execute(al::NerveKeeper* a1)
{
    ((SaveDataAccessSequence*)a1->mHost)->exeLoad();
}
