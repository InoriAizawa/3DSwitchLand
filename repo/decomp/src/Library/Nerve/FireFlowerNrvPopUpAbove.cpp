#include "Library/Nerve/FireFlowerNrvPopUpAbove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/FireFlower.hpp"
#include "Library/Nerve/FireFlowerNrvOnGround.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void FireFlowerNrvPopUpAbove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((FireFlower*)a1->mHost, &sFireFlowerNrvOnGround);
}
