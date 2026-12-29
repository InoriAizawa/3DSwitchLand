#include "Library/Nerve/InkOnScreenNrvEnd.hpp"

#include "Layout/InkOnScreen.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

const char* InkOnScreenNrvEnd::getActionName()
{
    return "End";
}

void InkOnScreenNrvEnd::execute(al::NerveKeeper* a1)
{
    InkOnScreen* host = (InkOnScreen*)a1->mHost;
    host->kill();
}
