#include "Library/Nerve/FireFlowerNrvAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/FireFlower.hpp"
#include "Library/Nerve/FireFlowerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void FireFlowerNrvAppearOnSpot::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((FireFlower*)a1->mHost, &sFireFlowerNrvWait);
}
