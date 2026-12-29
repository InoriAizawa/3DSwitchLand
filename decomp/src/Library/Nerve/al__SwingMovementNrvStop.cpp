#include "Library/Nerve/al__SwingMovementNrvStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__SwingMovementNrvMove.hpp"

void al::SwingMovementNrvStop::execute(al::NerveKeeper* a1)
{
    al::SwingMovement* host = (al::SwingMovement*)a1->mHost;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 3)) return;
    al::setNerve((al::LiveActor*)host, &sSwingMovementNrvMove);
}
