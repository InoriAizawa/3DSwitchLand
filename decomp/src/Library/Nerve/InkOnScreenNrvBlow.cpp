#include "Library/Nerve/InkOnScreenNrvBlow.hpp"

#include "Layout/InkOnScreen.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

const char* InkOnScreenNrvBlow::getActionName()
{
    return "Blow";
}

void InkOnScreenNrvBlow::execute(al::NerveKeeper* a1)
{
    InkOnScreen* host = (InkOnScreen*)a1->mHost;
    host->kill();
}
