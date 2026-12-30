#include "Library/Nerve/BoomerangFlowerNrvPopUpFront.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Library/Nerve/BoomerangFlowerNrvOnGround.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BoomerangFlowerNrvPopUpFront::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangFlower*)a1->mHost, &sBoomerangFlowerNrvOnGround);
}
