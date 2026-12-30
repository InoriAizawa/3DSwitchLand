#include "Library/Nerve/KinokoOneUpNrvPopUpStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Library/Nerve/KinokoOneUpNrvLand.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoOneUpNrvPopUpStop::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoOneUp*)a1->mHost, &sKinokoOneUpNrvLand);
}
