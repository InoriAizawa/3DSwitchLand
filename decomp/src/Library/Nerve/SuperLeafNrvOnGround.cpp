#include "Library/Nerve/SuperLeafNrvOnGround.hpp"

#include "Item/SuperLeaf.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperLeafNrvOnGround::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((SuperLeaf*)a1->mHost);
}
