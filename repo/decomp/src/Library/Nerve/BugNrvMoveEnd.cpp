#include "Library/Nerve/BugNrvMoveEnd.hpp"

#include "Enemy/Bug.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BugNrvWait.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BugNrvMoveEnd::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans;
    Bug* host = (Bug*)a1->mHost;
    al::scaleVelocity(host, 0.9f);
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 y = vector3f->y;
    f32 x5 = vector3f->x;
    f32 z = vector3f->z;
    trans.y = y;
    trans.z = z;
    trans.x = x5;
    f32 baseY = host->mInitPosition.y;
    trans.y = baseY + (y - baseY) * 0.9f;
    al::setTrans(host, trans);
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sBugNrvWait);
}
