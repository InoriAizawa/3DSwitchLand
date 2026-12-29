#include "Library/Nerve/SuperLeafSpecialNrvPopUpAbove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvOnGround.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void SuperLeafSpecialNrvPopUpAbove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((SuperLeafSpecial*)a1->mHost, &sSuperLeafSpecialNrvOnGround);
}
