#include "Library/Nerve/KinokoPoisonNrvAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoPoison.hpp"
#include "Library/Nerve/KinokoPoisonNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KinokoPoisonNrvAppear::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoPoison*)a1->mHost, &sKinokoPoisonNrvMove);
}
