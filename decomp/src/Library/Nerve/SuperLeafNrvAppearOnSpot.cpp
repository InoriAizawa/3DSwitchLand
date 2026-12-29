#include "Library/Nerve/SuperLeafNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperLeaf.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperLeafNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((SuperLeaf*)a1->mHost, &sSuperLeafNrvWait);
}
