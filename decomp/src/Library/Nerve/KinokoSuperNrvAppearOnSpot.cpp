#include "Library/Nerve/KinokoSuperNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Nerve/KinokoSuperNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoSuperNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoSuper*)a1->mHost, &sKinokoSuperNrvMove);
}
