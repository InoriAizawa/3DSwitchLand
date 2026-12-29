#include "Enemy/BombHei.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BombHeiNrvThrow.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"

void BombHei::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::updatePoseQuat(this, quat);
    al::setVelocity(this, velocity);
    makeActorAppeared();
    al::invalidateClipping(this);
    al::setNerve(this, &sBombHeiNrvThrow);
}
