#include "Item/CoinPopUp.hpp"
#include "Item/CoinPopUpParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinPopUpNrvPopUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void CoinPopUp::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    sead::Vector3f upDir;
    sead::Vector3f popUpVelocity2;
    sead::Vector3f popUpVelocity;
    f32 popUpSpeed;
    al::emitEffect(&((al::IUseEffectKeeper&)*this), "Track", NULL);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 upZ = -gravity->z;
    f32 upY = -gravity->y;
    upDir.x = -gravity->x;
    upDir.y = upY;
    upDir.z = upZ;
    al::LiveActor::appear();
    al::setTrans(this, trans);
    if (al::isInWater(al::getTrans(this))) {
        popUpSpeed = 20.0f;
    } else {
        popUpSpeed = 50.0f;
    }
    popUpVelocity.setMul(upDir, popUpSpeed);
    popUpVelocity2 = popUpVelocity;
    al::setVelocity(this, popUpVelocity2);
    al::resetPosition(this);
    mLifeTimer->start(0x12C);
    al::startHitReaction(this, "\203\122\203\103\203\223\203\174\203\142\203\166\203\101\203\142\203\166" /* コインポップアップ */);
    al::invalidateHitSensors(this);
    al::onCollide(this);
    mIsCountUp = false;
    al::setNerve(this, &sCoinPopUpNrvPopUp);
    al::setVelocity(this, velocity);
}
