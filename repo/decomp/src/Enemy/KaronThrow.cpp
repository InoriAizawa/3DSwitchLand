#include "Enemy/KaronThrow.hpp"

#include "Enemy/Karon.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KaronNrvJumpOut.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Math/Vector.hpp"

void Karon::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::calcFrontDirByQuat(al::getFrontPtr(this), quat);
    al::setVelocity(this, velocity);
    appear();
    al::onCollide(this);
    al::invalidateClipping(this);
    al::setNerve(this, &sKaronNrvJumpOut);
}

bool Karon::isEnableThrow()
{
    return al::isDead(this);
}
