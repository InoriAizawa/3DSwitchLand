#include "Library/Nerve/SuperLeafSpecialNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void SuperLeafSpecialNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((SuperLeafSpecial*)a1->mHost, &sSuperLeafSpecialNrvWait);
}
