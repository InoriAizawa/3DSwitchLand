#include "Library/Nerve/KinokoOneUpNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Library/Nerve/KinokoOneUpNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoOneUpNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((KinokoOneUp*)a1->mHost, &sKinokoOneUpNrvMove);
}
