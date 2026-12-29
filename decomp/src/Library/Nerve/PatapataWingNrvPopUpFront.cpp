#include "Library/Nerve/PatapataWingNrvPopUpFront.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/PatapataWing.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PatapataWingNrvPopUpFront::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((PatapataWing*)a1->mHost, &sPatapataWingNrvWait);
}
