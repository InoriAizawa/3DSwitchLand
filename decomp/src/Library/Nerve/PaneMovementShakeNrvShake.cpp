#include "Library/Nerve/PaneMovementShakeNrvShake.hpp"

#include "Layout/PaneMovementShake.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PaneMovementShakeNrvShake::execute(al::NerveKeeper* a1)
{
    ((PaneMovementShake*)a1->mHost)->exeShake();
}
