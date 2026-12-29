#include "Library/Nerve/BoomerangFlowerNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Library/Nerve/BoomerangFlowerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void BoomerangFlowerNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BoomerangFlower*)a1->mHost, &sBoomerangFlowerNrvWait);
}
