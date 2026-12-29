#include "Library/Nerve/BoomerangFlowerNrvPopUpAbove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Library/Nerve/BoomerangFlowerNrvOnGround.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BoomerangFlowerNrvPopUpAbove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangFlower*)a1->mHost, &sBoomerangFlowerNrvOnGround);
}
