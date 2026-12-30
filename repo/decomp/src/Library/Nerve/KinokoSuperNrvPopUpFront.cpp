#include "Library/Nerve/KinokoSuperNrvPopUpFront.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Nerve/KinokoSuperNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoSuperNrvPopUpFront::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoSuper*)a1->mHost, &sKinokoSuperNrvMove);
}
