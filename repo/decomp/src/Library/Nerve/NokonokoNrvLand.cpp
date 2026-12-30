#include "Library/Nerve/NokonokoNrvLand.hpp"

#include "Enemy/Nokonoko.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NokonokoNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void NokonokoNrvLand::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    Nokonoko* host = (Nokonoko*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Land");
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    vector.setMul(al::getGravity(host), 15.0f);
    *vector3f = vector;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sNokonokoNrvWalk);
}
