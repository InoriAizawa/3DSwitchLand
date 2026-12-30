#include "Enemy/Kuribo.hpp"
#include "Enemy/KuriboParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KuriboNrvJumpOut.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Math/Vector.hpp"

void Kuribo::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::calcFrontDirByQuat(al::getFrontPtr(this), quat);
    al::setVelocity(this, velocity);
    appear();
    al::invalidateClipping(this);
    al::setNerve(this, &sKuriboNrvJumpOut);
}

bool Kuribo::isEnableThrow()
{
    return al::isDead(this);
}
