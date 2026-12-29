#include "Library/Nerve/ProductStateMysteryBoxNrvPlay.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"

void ProductStateMysteryBoxNrvPlay::execute(al::NerveKeeper* a1)
{
    ((ProductStateMysteryBox*)a1->mHost)->exePlay();
}
