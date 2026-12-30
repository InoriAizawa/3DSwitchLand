#include "Item/ItemMoveVelocity.hpp"

#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void rp::addVelocityItemMove(al::LiveActor* actor, ItemMoveParam* moveParam)
{
    rp::addVelocityFrontAndFall(actor, moveParam->mAccel, moveParam->mGravityAccel, moveParam->mGroundFriction, moveParam->mAirFriction);
}

void rp::addVelocityFrontAndFall(al::LiveActor* actor, f32 accel, f32 gravityAccel, f32 groundFriction, f32 airFriction)
{
    sead::Vector3f dir;
    sead::Vector3f accelVec;
    sead::Vector3f accelVecTmp;
    if (!al::isOnGround(actor, 0)) {
        al::addVelocityToGravity(actor, gravityAccel);
        al::scaleVelocityHV(actor, airFriction, airFriction);
        return;
    }
    sead::Vector3f* velocity = &al::getVelocity(actor);
    al::verticalizeVec(&dir, al::getGravity(actor), *velocity);
    if (al::normalizeOrZero(&dir)) al::calcFrontDir(&dir, actor);
    accelVecTmp.setMul(dir, accel);
    accelVec = accelVecTmp;
    al::addVelocity(actor, accelVec);
    al::scaleVelocity(actor, groundFriction);
}
