#include "Library/Nerve/al__SwingMovementNrvMove.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__SwingMovementNrvStop.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

void al::SwingMovementNrvMove::execute(al::NerveKeeper* a1)
{
    al::SwingMovement* host = (al::SwingMovement*)a1->mHost;
    if (host->calcAngle()) al::setNerve((al::LiveActor*)host, &sSwingMovementNrvStop);
    s32 cycleStep = host->mCycleStep;
    host->mStep = modi(host->mStep + cycleStep + 1, cycleStep);
}
