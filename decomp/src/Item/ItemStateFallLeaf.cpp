#include "Item/ItemStateFallLeaf.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveVelocity.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStateFallLeafNrvFall.hpp"
#include "Library/Nerve/ItemStateFallLeafNrvLand.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void ItemStateFallLeaf::kill()
{
    mIsDead = true;
}

void ItemStateFallLeaf::appear()
{
    al::setNerve((al::LiveActor*)this, &sItemStateFallLeafNrvFall);
    sead::Vector3f* vector3f = al::getVelocityPtr(mActor);
    vector3f->x *= 0.3f;
    f32* p = &al::getVelocityPtr(mActor)->y;
    *p *= 0.5f;
    f32* p2 = &al::getVelocityPtr(mActor)->z;
    *p2 *= 0.3f;
    al::startActionWithoutInteraction(mActor, "FallLeaf");
    al::validateHitSensors(mActor);
    mIsDead = false;
}

void ItemStateFallLeafNrvFall::execute(al::NerveKeeper* a1)
{
    sead::Vector3f groundTrans;
    sead::Vector3f arrow;
    ItemStateFallLeaf* host = (ItemStateFallLeaf*)a1->mHost;
    al::Triangle triangle;
    arrow.x = 0.0f;
    arrow.y = -150.0f;
    arrow.z = 0.0f;
    if (al::getFirstPolyOnArrow(&groundTrans, &triangle, al::getTrans(host->mActor), arrow, NULL, NULL)) {
        s32 actionFrame = toInt(al::getActionFrame(host->mActor));
        sead::Vector3f* vector3f = &al::getTrans(host->mActor);
        f32 x12 = groundTrans.x - vector3f->x;
        f32 x13 = groundTrans.y - vector3f->y;
        f32 x14 = groundTrans.z - vector3f->z;
        f32 distance = __builtin_sqrtf(x12 * x12 + x13 * x13 + x14 * x14);
        if ((u32)(actionFrame - 0xA) >= 0x1A || distance < 100.0f) {
            al::getVelocityPtr(host->mActor)->y = distance * -0.1f;
            al::setNerve((al::LiveActor*)host, &sItemStateFallLeafNrvLand);
            return;
        }
    }
    if (al::isOnGround(host->mActor, 0)) {
        host->kill();
        return;
    }
    ItemMoveParam* moveParam = host->mMoveParam;
    rp::addVelocityFrontAndFall(host->mActor, moveParam->mAccel, 0.4f, moveParam->mGroundFriction, moveParam->mAirFriction);
}

ItemStateFallLeaf::ItemStateFallLeaf(al::LiveActor* actor, ItemMoveParam* param)
{
    mActor = actor;
    mMoveParam = param;
    initNerve(&sItemStateFallLeafNrvFall, 0);
}

void ItemStateFallLeafNrvLand::execute(al::NerveKeeper* a1)
{
    ItemStateFallLeaf* host = (ItemStateFallLeaf*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "LandLeaf");
    if (!al::isOnGround(host->mActor, 0)) return;
    host->kill();
}
