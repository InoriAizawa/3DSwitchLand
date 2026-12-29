#include "Library/Nerve/BlockStateNoteNrvJump.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateNote.hpp"

void BlockStateNoteNrvJump::execute(al::NerveKeeper* a1)
{
    ((BlockStateNote*)a1->mHost)->exeJump();
}
