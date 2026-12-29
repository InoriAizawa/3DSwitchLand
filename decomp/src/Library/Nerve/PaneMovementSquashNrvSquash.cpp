#include "Library/Nerve/PaneMovementSquashNrvSquash.hpp"

#include "Layout/PaneMovementSquash.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PaneMovementSquashNrvSquash::execute(al::NerveKeeper* a1)
{
    ((PaneMovementSquash*)a1->mHost)->exeSquash();
}
