#include "Item/ItemMoveUtil.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemMoveVelocity.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Types.hpp"

void rp::updateItemMove(al::LiveActor* actor, ItemMoveParam* param)
{
    sead::Vector3f prevVelocity;
    sead::Vector3f moveDir;
    sead::Vector3f velocity;
    s32 y;
    s32 moveParam = (s32)param;
    if (al::isInWater(al::getTrans(actor))) moveParam += 16;
    rp::addVelocityFrontAndFall(actor, field<f32>(moveParam, 0x0), field<f32>(moveParam, 0x4), field<f32>(moveParam, 0x8), field<f32>(moveParam, 0xC));
    if (al::isCollidedWall(actor)) {
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        s32 x15 = bits(vector3f->x);
        y = bits(vector3f->y);
        prevVelocity.z = vector3f->z;
        prevVelocity.x = flt(x15);
        prevVelocity.y = flt(y);
        velocity = prevVelocity;
        al::reboundVecRestrict(&velocity, *al::getCollidedWallNormal(actor), 1.0f, 0.0f);
        if (!al::isParallelDirection(prevVelocity, al::getGravity(actor), 0.01f)) al::setVelocity(actor, velocity);
    }
    sead::Vector3f* vector3f2 = &al::getVelocity(actor);
    f32 x35 = vector3f2->x;
    f32 y2 = vector3f2->y;
    moveDir.z = vector3f2->z;
    moveDir.x = x35;
    moveDir.y = y2;
    if (!al::normalizeOrZero(&moveDir)) al::turnFrontToDirDegreeH(actor, al::getFrontPtr(actor), moveDir, 15.0f);
}

bool rp::killItemByFloorCode(al::LiveActor* actor)
{
    if (!al::isCollided(actor) || (!rp::isCollidedFloorCode2(actor) && !rp::isCollidedFloorCode3(actor))) return false;
    actor->kill();
    return true;
}

void rp::turnToCamera(al::LiveActor* actor)
{
    sead::Vector3f vector;
    sead::Vector3f up;
    sead::Vector3f toCamera;
    sead::Quatf quat;
    sead::Vector3f* vector3f = al::getSceneCameraPos();
    vector.setSub(*vector3f, al::getTrans(actor));
    toCamera = vector;
    sead::Vector3f* vector3f2 = &al::getGravity(actor);
    f32 x9 = -vector3f2->y;
    f32 x10 = -vector3f2->z;
    up.x = -vector3f2->x;
    up.y = x9;
    up.z = x10;
    al::makeQuatUpFront(&quat, up, toCamera);
    al::updatePoseQuat(actor, quat);
}
