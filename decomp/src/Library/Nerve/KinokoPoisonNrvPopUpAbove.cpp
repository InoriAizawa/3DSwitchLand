#include "Library/Nerve/KinokoPoisonNrvPopUpAbove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoPoison.hpp"
#include "Library/Nerve/KinokoPoisonNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KinokoPoisonNrvPopUpAbove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoPoison*)a1->mHost, &sKinokoPoisonNrvMove);
}
