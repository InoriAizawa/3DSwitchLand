#include "Library/Nerve/KinokoSuperNrvPopUpStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Nerve/KinokoSuperNrvLand.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoSuperNrvPopUpStop::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoSuper*)a1->mHost, &sKinokoSuperNrvLand);
}
