#include "Library/Nerve/GuideMiiPresentNrvWait.hpp"

#include "Layout/GuideMiiPresent.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void GuideMiiPresentNrvWait::execute(al::NerveKeeper* a1)
{
    ((GuideMiiPresent*)a1->mHost)->exeWait();
}
