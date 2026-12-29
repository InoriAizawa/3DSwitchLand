#include "Library/Nerve/SuperStarNrvBound.hpp"

#include "Item/SuperStar.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperStarNrvBound::execute(al::NerveKeeper* a1)
{
    ((SuperStar*)a1->mHost)->exeBound();
}
