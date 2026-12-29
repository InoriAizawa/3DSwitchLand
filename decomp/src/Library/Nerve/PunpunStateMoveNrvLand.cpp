#include "Library/Nerve/PunpunStateMoveNrvLand.hpp"

#include "Boss/PunpunStateMove.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"

void PunpunStateMoveNrvLand::execute(al::NerveKeeper* a1)
{
    PunpunStateMove* host = (PunpunStateMove*)a1->mHost;
    al::addVelocityToGravity(host->mActor, 0.5f);
    al::scaleVelocity(host->mActor, 0.86f);
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
