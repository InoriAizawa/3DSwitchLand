#include "Item/ItemAppear.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void rp::appearItem(al::LiveActor* item, const sead::Vector3f& trans, const sead::Quatf& quat, al::Nerve* nerve)
{
    al::setTrans(item, trans);
    al::updatePoseQuat(item, quat);
    al::setVelocityZero(item);
    al::invalidateClipping(item);
    al::invalidateHitSensors(item);
    item->appear();
    al::setNerve(item, nerve);
}

void al::setNerve(al::LiveActor* actor, al::Nerve* nerve)
{
    actor->getNerveKeeper()->setNerve(nerve);
}
