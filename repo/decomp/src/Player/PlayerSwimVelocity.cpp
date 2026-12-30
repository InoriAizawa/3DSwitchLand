#include "Player/PlayerSwimVelocity.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

// Takes the part along the direction out of the velocity and gives it back.
f32 rp::removeVelocityDir(sead::Vector3f* velocity, const sead::Vector3f& dir)
{
    sead::Vector3f dirVelocity;
    sead::Vector3f vector;
    f32 dirSpeed = dir.x * velocity->x + dir.y * velocity->y + dir.z * velocity->z;
    vector.setMul(dir, dirSpeed);
    dirVelocity = vector;
    velocity->setSub(*velocity, dirVelocity);
    return dirSpeed;
}

void rp::accelVelocityWithLimit(sead::Vector3f* velocity, const sead::Vector3f& dir, f32 accel, f32 maxSpeed)
{
    sead::Vector3f addVelocity;
    sead::Vector3f vector;
    vector.setMul(dir, accel);
    addVelocity = vector;
    velocity->setAdd(*velocity, addVelocity);
    f32 x8 = velocity->x;
    f32 y = velocity->y;
    f32 z = velocity->z;
    f32 speed = __builtin_sqrtf(x8 * x8 + y * y + z * z);
    if (speed > maxSpeed && speed > 0.0f) {
        f32 limitRate = maxSpeed / speed;
        velocity->x = x8 * limitRate;
        velocity->y = y * limitRate;
        velocity->z = z * limitRate;
    }
}

f32 rp::calcPlayerSwimSpeedV(PlayerInput* input, f32 speed, f32 gravityAccel)
{
    f32 newSpeed;
    PlayerConst* playerConst = rp::getPlayerConst();
    if (!input->isJumpTriggeredRecently()) {
        newSpeed = speed - gravityAccel;
        if (-playerConst->getSwimFallSpeedMax() > newSpeed) newSpeed = -playerConst->getSwimFallSpeedMax();
    } else {
        newSpeed = playerConst->getSwimPaddleSpeed() + speed;
        if (playerConst->getSwimPaddleSpeedMax() < newSpeed) newSpeed = playerConst->getSwimPaddleSpeedMax();
    }
    return newSpeed;
}

void rp::updatePlayerSwimVelocityH(sead::Vector3f* velocity, PlayerInput* input, PlayerProperty* property, PlayerCollision* collision, bool isPaddle)
{
    sead::Vector3f addVelocity;
    sead::Vector3f vector;
    sead::Vector3f sideVelocity;
    sead::Vector3f frontDir;
    sead::Vector3f moveDir;
    sead::Vector3f velocityDir;
    sead::Vector3f inputDir;
    f32 accel;
    f32 speedMax;
    sead::Vector3f* accelDir;
    PlayerConst* playerConst = rp::getPlayerConst();
    if (input->isMove()) {
        sead::Vector3f* moveInput = &input->getMoveInput();
        f32 x5 = moveInput->x;
        f32 y = moveInput->y;
        f32 z = moveInput->z;
        if (__builtin_sqrtf(x5 * x5 + y * y + z * z) >= 0.8f) {
            al::verticalizeVec(&inputDir, property->mUpVec, input->getMoveInput());
            if (!al::normalizeOrZero(&inputDir)) {
                f32 y2 = velocity->y;
                f32 z2 = velocity->z;
                velocityDir.x = velocity->x;
                velocityDir.y = y2;
                velocityDir.z = z2;
                if (!al::normalizeOrZero(&velocityDir) && velocityDir.x * inputDir.x + velocityDir.y * inputDir.y + velocityDir.z * inputDir.z <= -0.17364818f) {
                    velocity->setMul(*velocity, playerConst->getSwimBrakeRate());
                    goto L66;
                }
            }
        }
        al::verticalizeVec(&frontDir, property->mOppositeGravity, property->mFrontVec);
        if (!al::normalizeOrZero(&frontDir)) {
            f32 brakeRate = playerConst->getSwimBrakeRate();
            al::verticalizeVec(&sideVelocity, frontDir, *velocity);
            velocity->setSub(*velocity, sideVelocity);
            sideVelocity.setMul(sideVelocity, brakeRate);
            velocity->setAdd(*velocity, sideVelocity);
        }
    L66:;
        sead::Vector3f* moveInput12 = &input->getMoveInput();
        f32 x45 = moveInput12->x;
        f32 y3 = moveInput12->y;
        moveDir.z = moveInput12->z;
        moveDir.x = x45;
        moveDir.y = y3;
        al::verticalizeVec(&moveDir, property->mOppositeGravity, moveDir);
        al::normalizeOrZero(&moveDir);
        if (!collision->isOnGround()) {
            if (!isPaddle) {
                vector.setMul(moveDir, playerConst->getSwimFloatAccel());
                f32 y4 = vector.y;
                f32 z3 = vector.z;
                addVelocity.x = vector.x;
                addVelocity.y = y4;
                addVelocity.z = z3;
                velocity->setAdd(*velocity, addVelocity);
                f32 x65 = velocity->x;
                f32 y5 = velocity->y;
                f32 z4 = velocity->z;
                if (!(__builtin_sqrtf(x65 * x65 + y5 * y5 + z4 * z4) > playerConst->getSwimFloatSpeedMax())) return;
                goto LD1;
            }
            f32 paddleSpeedMax = playerConst->getSwimPaddleSpeedMaxH();
            accel = playerConst->getSwimPaddleAccelH();
            speedMax = paddleSpeedMax;
            accelDir = &moveDir;
        } else {
            PlayerConst* playerConst2 = rp::getPlayerConst();
            if (input->isHoldDash()) {
                f32 dashSpeedMax = playerConst2->getSwimDashSpeedMax();
                rp::accelVelocityWithLimit(velocity, moveDir, playerConst2->getSwimDashAccel(), dashSpeedMax);
                return;
            }
            f32 walkSpeedMax = playerConst2->getSwimWalkSpeedMax();
            accel = playerConst2->getSwimWalkAccel();
            speedMax = walkSpeedMax;
            accelDir = &moveDir;
        }
        rp::accelVelocityWithLimit(velocity, *accelDir, accel, speedMax);
        return;
    }
LD1:;
    velocity->setMul(*velocity, playerConst->getSwimBrakeRate());
}

void rp::updatePlayerVelocityByInput(sead::Vector3f* velocity, PlayerProperty* property, PlayerInput* input, f32 brakeAccel, f32 frontSpeedMin, f32 sideAccel)
{
    s32 b60[14];
    s32 y;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 frontInput = property->mFrontVec.x * moveInput->x + property->mFrontVec.y * moveInput->y + property->mFrontVec.z * moveInput->z;
    rp::getPlayerConst();
    if (frontInput < 0.0f) {
        f32 frontSpeed = property->mFrontVec.x * velocity->x + property->mFrontVec.y * velocity->y + property->mFrontVec.z * velocity->z;
        ((sead::Vector3f*)((s32)b60 + 0x24))->setMul(property->mFrontVec, frontSpeed);
        copy<3>(b60, (void*)((s32)b60 + 0x24));
        velocity->setSub(*velocity, *(sead::Vector3f*)b60);
        f32 newFrontSpeed = frontSpeed + brakeAccel * frontInput;
        if (newFrontSpeed < frontSpeedMin) newFrontSpeed = frontSpeedMin;
        ((sead::Vector3f*)((s32)b60 + 32))->setMul(property->mFrontVec, newFrontSpeed);
        copy<3>(b60, (void*)((s32)b60 + 32));
        velocity->setAdd(*velocity, *(sead::Vector3f*)b60);
    }
    sead::Vector3f* moveInput7 = &input->getMoveInput();
    s32 x18 = bits(moveInput7->x);
    y = bits(moveInput7->y);
    field<s32>(b60, 0x1C) = bits(moveInput7->z);
    field<s32>(b60, 0x14) = x18;
    field<s32>(b60, 0x18) = y;
    sead::Vector3f* vector3f = (sead::Vector3f*)al::normalizeOrZero((sead::Vector3f*)((s32)b60 + 0x14));
    if (!vector3f) {
        crossProduct((sead::Vector3f*)b60, &property->mUpVec, &property->mFrontVec);
        al::normalize((sead::Vector3f*)b60);
        ((sead::Vector3f*)((s32)b60 + 0x2C))->setMul(*(sead::Vector3f*)b60, (field<f32>(b60, 0x0) * field<f32>(b60, 0x14) + field<f32>(b60, 0x4) * field<f32>(b60, 0x18) + field<f32>(b60, 0x8) * field<f32>(b60, 0x1C)) * sideAccel);
        copy<3>((void*)((s32)b60 + 32), (void*)((s32)b60 + 0x2C));
        vector3f = velocity;
        vector3f->setAdd(*velocity, *(sead::Vector3f*)((s32)b60 + 32));
    }
}
