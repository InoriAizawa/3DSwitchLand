#include "Library/Nerve/DemoEndRollFlyControllerNrvEnd.hpp"

#include "Enemy/BlockDragon.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/BlockDragonNrvMove.hpp"
#include "Library/Nerve/BlockDragonNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"

void BlockDragon::startMove()
{
    if (!al::isNerve(this, &sBlockDragonNrvWait)) return;
    al::setNerve(this, &sBlockDragonNrvMove);
}

void DemoEndRollFlyControllerNrvEnd::execute(al::NerveKeeper* a1)
{

}
