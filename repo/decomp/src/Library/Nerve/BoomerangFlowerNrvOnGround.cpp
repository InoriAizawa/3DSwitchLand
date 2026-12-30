#include "Library/Nerve/BoomerangFlowerNrvOnGround.hpp"

#include "Item/BoomerangFlower.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BoomerangFlowerNrvOnGround::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((BoomerangFlower*)a1->mHost);
}
