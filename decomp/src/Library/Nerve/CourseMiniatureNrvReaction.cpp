#include "Library/Nerve/CourseMiniatureNrvReaction.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseMiniature.hpp"

void CourseMiniatureNrvReaction::execute(al::NerveKeeper* a1)
{
    ((CourseMiniature*)a1->mHost)->exeReaction();
}
