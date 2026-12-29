#include "Library/Nerve/ChoropuNrvWait.hpp"

#include "Enemy/Choropu.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ChoropuNrvTurn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "System/StaticInitializersBubble.hpp"

void ChoropuNrvWait::execute(al::NerveKeeper* a1)
{
    Choropu* host = (Choropu*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "Wait");
    }
    if (!al::isOnGround(host, 0)) {
        al::addVelocityToGravity(host, 2.8f);
        al::scaleVelocity(host, 0.98f);
    } else {
        al::addVelocityToGravity(host, 0.5f);
        al::scaleVelocity(host, 0.86f);
    }
    if (!al::isGreaterStep(host, 0x2D)) return;
    al::setNerve(host, &sChoropuNrvTurn);
}
