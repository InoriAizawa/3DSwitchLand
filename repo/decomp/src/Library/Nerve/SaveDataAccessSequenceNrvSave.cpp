#include "Library/Nerve/SaveDataAccessSequenceNrvSave.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccessSequence.hpp"

void SaveDataAccessSequenceNrvSave::execute(al::NerveKeeper* a1)
{
    ((SaveDataAccessSequence*)a1->mHost)->exeSave();
}
