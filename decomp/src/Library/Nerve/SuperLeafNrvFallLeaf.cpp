#include "Library/Nerve/SuperLeafNrvFallLeaf.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperLeaf.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafNrvOnGround.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperLeafNrvFallLeaf::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((SuperLeaf*)a1->mHost, &sSuperLeafNrvOnGround);
}
