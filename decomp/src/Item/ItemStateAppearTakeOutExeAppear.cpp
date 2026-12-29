#include "Item/ItemStateAppearTakeOutExeAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemMoveVelocity.hpp"
#include "Item/ItemStateAppearTakeOut.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void ItemStateAppearTakeOut::exeAppear()
{
    bool isLanded = al::isOnGround(mActor, 0);
    al::LiveActor* actor = mActor;
    if (isLanded) {
        al::validateHitSensors(actor);
        al::tryStartAction(mActor, "Land");
        kill();
        return;
    }
    s32 isInWater = al::isInWater(al::getTrans(actor));
    if (!mIsInWater) {
        if (al::isGreaterEqualStep((al::IUseNerve*)this, 8)) al::validateHitSensors(mActor);
        ItemMoveParam* moveParam = mMoveParam;
        rp::addVelocityFrontAndFall(mActor, moveParam->mAccel, 2.4f, moveParam->mGroundFriction, moveParam->mAirFriction);
    } else {
        if (al::isGreaterEqualStep((al::IUseNerve*)this, 0x14)) al::validateHitSensors(mActor);
        ItemMoveParam* moveParam2 = mMoveParam;
        rp::updateItemMoveVelocity(mActor, moveParam2->mAccelInWater, 1.2f, moveParam2->mGroundFrictionInWater, 0.96f, 0.85f);
    }
    if (!mIsInWater && isInWater != 0) {
        sead::Vector3f* trans = &al::getTrans(mActor);
        f32 x25 = trans->x;
        f32 y = trans->y;
        mRipplePos.z = trans->z;
        mRipplePos.x = x25;
        mRipplePos.y = y;
        al::startHitReaction(mActor, "\222\205\220\205" /* 着水 */);
    }
    mIsInWater = isInWater;
}
