#include "Library/Nerve/FireFlowerNrvOnGround.hpp"

#include "Item/FireFlower.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FireFlowerNrvOnGround::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((FireFlower*)a1->mHost);
}
