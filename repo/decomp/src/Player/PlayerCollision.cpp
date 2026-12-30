#include "Player/PlayerGroundFollower.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Collision/CollisionCheckArrow.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Message/MessageTagPageBreak.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerArrowChecker.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionContact.hpp"
#include "Player/PlayerCollisionPartsMtxGetter.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSphereChecker.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

extern u8 data_003AE008[];
extern u8 data_003B15DC[];

void PlayerCollision::setSmallBody()
{
    mIsSmallBody = true;
}

// Ground that jumps by 200 units or more in a frame takes the player along only that far.
void PlayerCollision::moveOnGround()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f prevPos;
    sead::Vector3f groundMove;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f moveVec;
    sead::Vector3f vector;
    PlayerProperty* property;
    PlayerCollisionContact* groundContact6;
    f32 x49;
    f32 y;
    f32 z;
    f32 groundMoveLength;
    groundMove.x = 0.0f;
    groundMove.y = 0.0f;
    groundMove.z = 0.0f;
    if (isOnGround()) {
        PlayerCollisionContact* groundContact = mGroundContact;
        if (vcall<s32>(groundContact, 0x1C) != 1) {
            prevPos = mProperty->mPosition;
            PlayerCollisionContact* groundContact2 = mGroundContact;
            al::CollisionParts* collisionParts = (al::CollisionParts*)vcall<s32>(groundContact2, 0x14);
            mGroundFollower->follow(mProperty, &mGroundVelocity, &mGroundRotateMove, &mGroundRotateAxis, collisionParts);
            vector.setSub(mProperty->mPosition, prevPos);
            groundMove = vector;
            if (al::isInAreaObj("BugFixBalanceTruckArea", mProperty->mPosition)) {
                PlayerCollisionContact* groundContact3 = mGroundContact;
                if (vcall<s32>(groundContact3, 0x14) != 0) {
                    PlayerCollisionContact* groundContact4 = mGroundContact;
                    s32 v8 = vcall<s32>(groundContact4, 0x14);
                    if (field<s32>(v8, 0x120) != 0) {
                        PlayerCollisionContact* groundContact5 = mGroundContact;
                        if (al::isSensorHostName((al::HitSensor*)field<s32>(vcall<s32>(groundContact5, 0x14), 0x120), "BalanceTruck")) goto L5E;
                    }
                }
            }
            groundContact6 = mGroundContact;
            if (vcall<s32>(groundContact6, 0x14) != 0) {
                PlayerCollisionContact* groundContact7 = mGroundContact;
                s32 v13 = vcall<s32>(groundContact7, 0x14);
                if (field<s32>(v13, 0x120) != 0) {
                    PlayerCollisionContact* groundContact8 = mGroundContact;
                    if (al::isSensorHostName((al::HitSensor*)field<s32>(vcall<s32>(groundContact8, 0x14), 0x120), "BoneRollerCoasterParts")) goto L5E;
                }
            }
            x49 = groundMove.x;
            y = groundMove.y;
            z = groundMove.z;
            groundMoveLength = __builtin_sqrtf(x49 * x49 + y * y + z * z);
            if (groundMoveLength < 200.0f) {
                mProperty->mPosition = prevPos;
                goto L81;
            }
            if (0.0f < groundMoveLength) {
                f32 x51 = 200.0f / groundMoveLength;
                groundMove.x = x49 * x51;
                groundMove.y = y * x51;
                groundMove.z = z * x51;
            }
            property = mProperty;
            property->mPosition.setSub(property->mPosition, groundMove);
            goto L81;
        L5E:;
            groundMove.x = 0.0f;
            groundMove.y = 0.0f;
            groundMove.z = 0.0f;
        }
    }
L81:;
    clearContacts();
    vector4.setAdd(mProperty->mVelocity, mPushMin);
    f32 y2 = vector4.y;
    f32 z2 = vector4.z;
    vector2.x = vector4.x;
    vector2.y = y2;
    vector2.z = z2;
    vector5.setAdd(vector2, mPushMax);
    f32 y3 = vector5.y;
    f32 z3 = vector5.z;
    vector3.x = vector5.x;
    vector3.y = y3;
    vector3.z = z3;
    vector6.setAdd(vector3, groundMove);
    f32 y4 = vector6.y;
    f32 z4 = vector6.z;
    moveVec.x = vector6.x;
    moveVec.y = y4;
    moveVec.z = z4;
    move(moveVec, false, 30.0f);
    clearPush();
}

// Bits 1 ground, 2 ceiling, 4 front, 8 back, 10 left and 20 right leave out that side.
void PlayerCollision::limitVelocity(u32 skipFlags)
{
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f sideDir;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 frontSpeed;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 hitSpeedMax3 = playerConst->getHitSpeedMax();
    PlayerProperty* property = mProperty;
    f32 speedMax = hitSpeedMax3;
    f32 upSpeed = property->mOppositeGravity.x * property->mVelocity.x + property->mOppositeGravity.y * property->mVelocity.y + property->mOppositeGravity.z * property->mVelocity.z;
    if ((s32)(skipFlags & 1) != 0) {
        if ((s32)(skipFlags & 2) != 0) {
            PlayerProperty* property2 = mProperty;
            frontSpeed = property2->mFrontVec.x * property2->mVelocity.x + property2->mFrontVec.y * property2->mVelocity.y + property2->mFrontVec.z * property2->mVelocity.z;
            if ((s32)(skipFlags & 4) == 0) goto L5B;
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    } else if (!isOnGround()) {
        if ((s32)(skipFlags & 2) != 0) {
            PlayerProperty* property3 = mProperty;
            frontSpeed = property3->mFrontVec.x * property3->mVelocity.x + property3->mFrontVec.y * property3->mVelocity.y + property3->mFrontVec.z * property3->mVelocity.z;
            if ((s32)(skipFlags & 4) == 0) goto L5B;
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    } else if (!(upSpeed < -speedMax)) {
        if ((s32)(skipFlags & 2) != 0) {
            PlayerProperty* property4 = mProperty;
            frontSpeed = property4->mFrontVec.x * property4->mVelocity.x + property4->mFrontVec.y * property4->mVelocity.y + property4->mFrontVec.z * property4->mVelocity.z;
            if ((s32)(skipFlags & 4) == 0) goto L5B;
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    } else {
        PlayerProperty* property5 = mProperty;
        al::verticalizeVec(&property5->mVelocity, property5->mOppositeGravity, property5->mVelocity);
        PlayerProperty* property6 = mProperty;
        vector.setMul(property6->mOppositeGravity, -speedMax);
        vector2 = vector;
        property6->mVelocity.setAdd(property6->mVelocity, vector2);
        if ((s32)(skipFlags & 2) != 0) {
            PlayerProperty* property7 = mProperty;
            frontSpeed = property7->mFrontVec.x * property7->mVelocity.x + property7->mFrontVec.y * property7->mVelocity.y + property7->mFrontVec.z * property7->mVelocity.z;
            if ((s32)(skipFlags & 4) == 0) goto L5B;
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    }
    if (!isTouchCeiling()) {
        PlayerProperty* property8 = mProperty;
        frontSpeed = property8->mFrontVec.x * property8->mVelocity.x + property8->mFrontVec.y * property8->mVelocity.y + property8->mFrontVec.z * property8->mVelocity.z;
        if ((s32)(skipFlags & 4) != 0) {
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    } else if (!(upSpeed > speedMax)) {
        PlayerProperty* property9 = mProperty;
        frontSpeed = property9->mFrontVec.x * property9->mVelocity.x + property9->mFrontVec.y * property9->mVelocity.y + property9->mFrontVec.z * property9->mVelocity.z;
        if ((s32)(skipFlags & 4) != 0) {
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    } else {
        PlayerProperty* property10 = mProperty;
        al::verticalizeVec(&property10->mVelocity, property10->mOppositeGravity, property10->mVelocity);
        PlayerProperty* property11 = mProperty;
        vector3.setMul(property11->mOppositeGravity, speedMax);
        vector4 = vector3;
        property11->mVelocity.setAdd(property11->mVelocity, vector4);
        PlayerProperty* property12 = mProperty;
        frontSpeed = property12->mFrontVec.x * property12->mVelocity.x + property12->mFrontVec.y * property12->mVelocity.y + property12->mFrontVec.z * property12->mVelocity.z;
        if ((s32)(skipFlags & 4) != 0) {
            if ((s32)(skipFlags & 8) != 0) goto L94;
            goto L78;
        }
    }
L5B:;
    if (!isTouchFrontWall()) {
        if ((s32)(skipFlags & 8) != 0) goto L94;
    } else if (!(frontSpeed > speedMax)) {
        if ((s32)(skipFlags & 8) != 0) goto L94;
    } else {
        PlayerProperty* property13 = mProperty;
        al::verticalizeVec(&property13->mVelocity, property13->mFrontVec, property13->mVelocity);
        PlayerProperty* property14 = mProperty;
        vector5.setMul(property14->mFrontVec, speedMax);
        vector6 = vector5;
        property14->mVelocity.setAdd(property14->mVelocity, vector6);
        if ((s32)(skipFlags & 8) != 0) goto L94;
    }
L78:;
    if (isTouchBackWall() && frontSpeed < -speedMax) {
        PlayerProperty* property15 = mProperty;
        al::verticalizeVec(&property15->mVelocity, property15->mFrontVec, property15->mVelocity);
        PlayerProperty* property16 = mProperty;
        vector7.setMul(property16->mFrontVec, -speedMax);
        vector8 = vector7;
        property16->mVelocity.setAdd(property16->mVelocity, vector8);
    }
L94:;
    PlayerProperty* property17 = mProperty;
    crossProduct(&sideDir, &property17->mFrontVec, &property17->mUpVec);
    al::normalize(&sideDir);
    PlayerProperty* property18 = mProperty;
    f32 sideSpeed = sideDir.x * property18->mVelocity.x + sideDir.y * property18->mVelocity.y + sideDir.z * property18->mVelocity.z;
    if ((s32)(skipFlags & 32) != 0) {
        if ((s32)(skipFlags & 16) != 0) return;
    } else {
        PlayerCollisionContact* rightWallContact = mRightWallContact;
        property18 = (PlayerProperty*)vcall<s32>(rightWallContact, 0x8);
        if (!property18) {
            if ((s32)(skipFlags & 16) != 0) return;
        } else if (!(sideSpeed > speedMax)) {
            if ((s32)(skipFlags & 16) != 0) return;
        } else {
            sead::Vector3f* vector3f = &mProperty->mVelocity;
            al::verticalizeVec(vector3f, sideDir, *vector3f);
            sead::Vector3f* vector3f2 = &mProperty->mVelocity;
            vector9.setMul(sideDir, speedMax);
            vector10 = vector9;
            property18 = (PlayerProperty*)vector3f2;
            property18->mPosition.setAdd(*vector3f2, vector10);
            if ((s32)(skipFlags & 16) != 0) return;
        }
    }
    PlayerCollisionContact* leftWallContact = mLeftWallContact;
    property18 = (PlayerProperty*)vcall<s32>(leftWallContact, 0x8);
    if (property18 && -speedMax > sideSpeed) {
        sead::Vector3f* vector3f3 = &mProperty->mVelocity;
        al::verticalizeVec(vector3f3, sideDir, *vector3f3);
        sead::Vector3f* vector3f4 = &mProperty->mVelocity;
        vector11.setMul(sideDir, -speedMax);
        vector12 = vector11;
        property18 = (PlayerProperty*)vector3f4;
        property18->mPosition.setAdd(*vector3f4, vector12);
    }
}

void PlayerCollision::addSpherePush(sead::Vector3f* pushMin, sead::Vector3f* pushMax, sead::Vector3f* movingPushMin, sead::Vector3f* movingPushMax, s32 index, const sead::Vector3f& sideDir)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f pushVec;
    sead::Vector3f vector;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    sead::Vector3f* movingReaction = &sphereChecker->getHitMovingReaction(index);
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    sead::Vector3f* hitNormal = &sphereChecker2->getHitNormal(index);
    PlayerSphereChecker* sphereChecker3 = mSphereChecker;
    if (!(movingReaction->x * hitNormal->x + movingReaction->y * hitNormal->y + movingReaction->z * hitNormal->z > 0.0f)) {
        sead::Vector3f* vector3f2 = &sphereChecker3->getHitNormal(index);
        PlayerSphereChecker* sphereChecker4 = mSphereChecker;
        vector2.setMul(*vector3f2, sphereChecker4->getHitDepth(index));
        pushVec = vector2;
        addPush(pushMin, pushMax, pushVec);
        PlayerSphereChecker* sphereChecker5 = mSphereChecker;
        al::CollisionParts* hitCollisionParts = sphereChecker5->getHitCollisionParts(index);
        if (!hitCollisionParts || hitCollisionParts->mFramesSinceMoved == 0 || hitCollisionParts->mPriority != -1) goto L75;
    } else {
        sead::Vector3f* vector3f3 = &sphereChecker3->getHitNormal(index);
        PlayerSphereChecker* sphereChecker6 = mSphereChecker;
        vector.setMul(*vector3f3, sphereChecker6->getHitDepth(index));
        vector4 = vector;
        PlayerSphereChecker* sphereChecker7 = mSphereChecker;
        vector3.setAdd(vector4, sphereChecker7->getHitMovingReaction(index));
        pushVec = vector3;
        addPush(pushMin, pushMax, pushVec);
        PlayerSphereChecker* sphereChecker8 = mSphereChecker;
        al::CollisionParts* hitCollisionParts7 = sphereChecker8->getHitCollisionParts(index);
        if (!hitCollisionParts7 || hitCollisionParts7->mFramesSinceMoved == 0 || hitCollisionParts7->mPriority != -1) goto L75;
    }
    addPush(movingPushMin, movingPushMax, pushVec);
L75:;
    recordWallHit(index, sideDir);
}

// One arrow at the player's middle, three around it, and one more behind it if the player dashes.
bool PlayerCollision::checkGround(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& start, f32 snapHeight, f32 unused, const sead::Vector3f& arrow)
{
    s32 work[66];
    field<f32>(work, 0x100) = snapHeight;
    field<f32>(work, 0x104) = unused;
    field<s32>(work, 0x70) = 0;
    field<s32>(work, 0x44) = 0;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 x = arrow.x;
    PlayerConst* playerConst2 = playerConst;
    f32 y = arrow.y;
    f32 z = arrow.z;
    PlayerArrowChecker* arrowChecker = mArrowChecker;
    f32 arrowLength = __builtin_sqrtf(x * x + y * y + z * z);
    arrowChecker->check(start, arrow);
    PlayerArrowChecker* arrowChecker2 = mArrowChecker;
    if (arrowChecker2->getHitNum() != 0) {
        s32 hitIndex = findNearestArrowHit(start);
        PlayerArrowChecker* arrowChecker3 = mArrowChecker;
        sead::Vector3f* hitNormal = &arrowChecker3->getHitNormal(hitIndex);
        sead::Vector3f* vector3f = &mProperty->mOppositeGravity;
        if (vector3f->x * hitNormal->x + vector3f->y * hitNormal->y + vector3f->z * hitNormal->z >= 0.5f) {
            ((sead::Vector3f*)((s32)work + 0xC4))->setAdd(start, arrow);
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0xC4));
            PlayerArrowChecker* arrowChecker4 = mArrowChecker;
            ((sead::Vector3f*)((s32)work + 0xC4))->setSub(*(sead::Vector3f*)((s32)work + 4), arrowChecker4->getHitPos(hitIndex));
            f32 x19 = field<f32>(work, 0xCC);
            f32 x20 = field<f32>(work, 0xC4);
            f32 x21 = field<f32>(work, 0xC8);
            f32 hitLength = __builtin_sqrtf(x20 * x20 + x21 * x21 + x19 * x19);
            if (0.0f < hitLength - 10.0f) {
                PlayerArrowChecker* arrowChecker5 = mArrowChecker;
                f32 depth = hitLength - (snapHeight + 10.0f);
                al::CollisionParts* hitCollisionParts = arrowChecker5->getHitCollisionParts(hitIndex);
                field<f32>(work, field<s32>(work, 0x70) * 4 + 0x48) = depth;
                field<s32>(work, field<s32>(work, 0x70) * 4 + 0x5C) = (s32)hitCollisionParts;
                field<s32>(work, 0x70)++;
                if (hitCollisionParts && hitCollisionParts->mFramesSinceMoved != 0 && hitCollisionParts->mPriority == -1) {
                    field<f32>(work, field<s32>(work, 0x44) * 4 + 0x1C) = depth;
                    field<s32>(work, field<s32>(work, 0x44) * 4 + 0x30) = (s32)hitCollisionParts;
                    field<s32>(work, 0x44)++;
                }
                PlayerArrowChecker* arrowChecker6 = mArrowChecker;
                PlayerCollisionContact* groundContact = mGroundContact;
                field<s32>(work, 0xC8) = arrowChecker6->getHitSoundCode(hitIndex);
                PlayerArrowChecker* arrowChecker7 = mArrowChecker;
                s32 wallCode = arrowChecker7->getHitWallCode(hitIndex);
                PlayerArrowChecker* arrowChecker8 = mArrowChecker;
                field<s32>(work, 0x14) = arrowChecker8->getHitFloorCode(hitIndex);
                PlayerArrowChecker* arrowChecker9 = mArrowChecker;
                field<s32>(work, 0x10) = (s32)arrowChecker9->getHitCollisionParts(hitIndex);
                PlayerArrowChecker* arrowChecker10 = mArrowChecker;
                sead::Vector3f* hitNormal7 = &arrowChecker10->getHitNormal(hitIndex);
                vcall<void>(groundContact, 0x4, (s32)hitNormal7, field<s32>(work, 0x10), field<s32>(work, 0x14), arrowLength - depth, wallCode, field<s32>(work, 0xC8));
            }
            PlayerArrowChecker* arrowChecker11 = mArrowChecker;
            al::CollisionParts* hitCollisionParts12 = arrowChecker11->getHitCollisionParts(hitIndex);
            addTouchedParts(mGroundParts, hitCollisionParts12);
        }
    }
    PlayerProperty* property = mProperty;
    copy<3>((void*)((s32)work + 0x74), &start);
    ((sead::Vector3f*)((s32)work + 4))->setMul(property->mFrontVec, rp::getPlayerBodyRadius() * 0.75f);
    f32 x38 = field<f32>(work, 0x8);
    f32 x39 = field<f32>(work, 0xC);
    field<f32>(work, 0x80) = field<f32>(work, 0x4);
    field<f32>(work, 0x84) = x38;
    field<f32>(work, 0x88) = x39;
    makeQuat((sead::Quatf*)((s32)work + 4), &property->mUpVec, 2.0943952f);
    makeRotation((sead::Matrix34f*)((s32)work + 0x8C), (sead::Quatf*)((s32)work + 4));
    s32 i = 0;
    do {
        ((sead::Vector3f*)((s32)work + 4))->setAdd(*(sead::Vector3f*)((s32)work + 128), *(sead::Vector3f*)((s32)work + 0x74));
        copy<3>((void*)((s32)work + 0xDC), (void*)((s32)work + 4));
        checkGroundArrow(*(sead::Vector3f*)((s32)work + 0xDC), arrow, start, arrowLength, snapHeight, (PlayerGroundDepthList*)((s32)work + 0x48), (PlayerGroundDepthList*)((s32)work + 0x1C));
        i++;
        transformVector((sead::Vector3f*)((s32)work + 128), (sead::Matrix34f*)((s32)work + 0x8C), (sead::Vector3f*)((s32)work + 128));
    } while ((u32)i < 3);
    PlayerProperty* property2 = mProperty;
    al::verticalizeVec((sead::Vector3f*)((s32)work + 0xD0), property2->mOppositeGravity, property2->mVelocity);
    f32 x64 = field<f32>(work, 0xD0);
    f32 x65 = field<f32>(work, 0xD4);
    f32 x66 = field<f32>(work, 0xD8);
    f32 speed = __builtin_sqrtf(x64 * x64 + x65 * x65 + x66 * x66);
    if (rp::isPadHoldDash(0) && speed > playerConst2->getWalkSpeedMax()) {
        f32 x72 = speed - playerConst2->getWalkSpeedMax();
        f32 x73 = playerConst2->getDashSpeedMax();
        f32 dashRate = x72 / (x73 - playerConst2->getWalkSpeedMax());
        if (dashRate < 0.0f) {
            dashRate = 0.0f;
        } else if (dashRate > 1.0f) {
            dashRate = 1.0f;
        }
        sead::Vector3f* vector3f2 = &mProperty->mFrontVec;
        ((sead::Vector3f*)((s32)work + 0xC4))->setMul(*vector3f2, playerConst2->getDashGroundCheckOffset() * dashRate);
        copy<3>(work, (void*)((s32)work + 0xC4));
        ((sead::Vector3f*)((s32)work + 0xC4))->setSub(start, *(sead::Vector3f*)work);
        copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0xC4));
        checkGroundArrow(*(sead::Vector3f*)((s32)work + 16), arrow, start, arrowLength, snapHeight, (PlayerGroundDepthList*)((s32)work + 0x48), (PlayerGroundDepthList*)((s32)work + 0x1C));
    }
    PlayerProperty* property3 = mProperty;
    f32 x86 = property3->mUpVec.x;
    f32 y2 = property3->mUpVec.y;
    outPush->z = property3->mUpVec.z;
    outPush->x = x86;
    outPush->y = y2;
    outPush->setMul(*outPush, ((PlayerGroundDepthList*)((s32)work + 0x48))->calcDepth());
    if (((PlayerGroundDepthList*)((s32)work + 0x1C))->calcDepth() > 0.0f) {
        PlayerProperty* property4 = mProperty;
        f32 x96 = property4->mUpVec.x;
        f32 y3 = property4->mUpVec.y;
        outMovingPush->z = property4->mUpVec.z;
        outMovingPush->x = x96;
        outMovingPush->y = y3;
        outMovingPush->setMul(*outMovingPush, ((PlayerGroundDepthList*)((s32)work + 0x1C))->calcDepth());
    }
    s32 isHit = field<s32>(work, 0x70);
    if (isHit != 0) isHit = 1;
    return isHit;
}

void PlayerCollision::checkLowerSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir, bool isCheckGround, bool isInWater)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f hitOffset;
    sead::Vector3f vector2;
    sead::Vector3f movingPushMax;
    sead::Vector3f pushMax;
    sead::Vector3f movingPushMin;
    sead::Vector3f pushMin;
    sead::Vector3f pushVec;
    sead::Vector3f vector;
    PlayerSphereChecker* sphereChecker16;
    f32 y;
    f32 z;
    f32 x = rp::getPlayerBodyRadius();
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    f32 bodyRadius = x;
    sphereChecker->check(center, bodyRadius);
    s32 i = 0;
    pushMin.x = 0.0f;
    pushMin.y = 0.0f;
    pushMin.z = 0.0f;
    pushMax.x = 0.0f;
    pushMax.y = 0.0f;
    pushMax.z = 0.0f;
    movingPushMin.x = 0.0f;
    movingPushMin.y = 0.0f;
    movingPushMin.z = 0.0f;
    movingPushMax.x = 0.0f;
    movingPushMax.y = 0.0f;
    movingPushMax.z = 0.0f;
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    if (sphereChecker2->getHitNum() != 0) {
        do {
            PlayerSphereChecker* sphereChecker3 = mSphereChecker;
            sead::Vector3f* hitNormal = &sphereChecker3->getHitNormal(i);
            sead::Vector3f* vector3f = &mProperty->mOppositeGravity;
            f32 upDot = vector3f->x * hitNormal->x + vector3f->y * hitNormal->y + vector3f->z * hitNormal->z;
            if (upDot < 0.5f && upDot >= -0.8660254f) addSpherePush(&pushMin, &pushMax, &movingPushMin, &movingPushMax, i, sideDir);
            if (isCheckGround) {
                PlayerSphereChecker* sphereChecker4 = mSphereChecker;
                hitOffset.setSub(sphereChecker4->getHitPos(i), center);
                f32 x19 = hitOffset.x;
                y = hitOffset.y;
                z = hitOffset.z;
                PlayerSphereChecker* sphereChecker5 = mSphereChecker;
                sead::Vector3f* hitNormal7 = &sphereChecker5->getHitNormal(i);
                sead::Vector3f* vector3f2 = &mProperty->mOppositeGravity;
                if (vector3f2->x * hitNormal7->x + vector3f2->y * hitNormal7->y + vector3f2->z * hitNormal7->z >= 0.5f) {
                    PlayerSphereChecker* sphereChecker6 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts = sphereChecker6->getHitCollisionParts(i);
                    if (hitCollisionParts->mFramesSinceMoved != 0) {
                        PlayerProperty* property = mProperty;
                        if (!(property->mFrontVec.x * x19 + property->mFrontVec.y * y + property->mFrontVec.z * z > bodyRadius * -0.4f) && !isInWater) goto LD8;
                    }
                    PlayerSphereChecker* sphereChecker7 = mSphereChecker;
                    sead::Vector3f* vector3f3 = &sphereChecker7->getHitNormal(i);
                    PlayerSphereChecker* sphereChecker8 = mSphereChecker;
                    f32 depth = sphereChecker8->getHitDepth(i) - 1.0f;
                    if (depth < 0.0f) depth = 0.0f;
                    vector.setMul(*vector3f3, depth);
                    vector2 = vector;
                    PlayerSphereChecker* sphereChecker9 = mSphereChecker;
                    vector4.setAdd(vector2, sphereChecker9->getHitMovingReaction(i));
                    pushVec = vector4;
                    addPush(&pushMin, &pushMax, pushVec);
                    PlayerSphereChecker* sphereChecker10 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts7 = sphereChecker10->getHitCollisionParts(i);
                    if (hitCollisionParts7 && hitCollisionParts7->mFramesSinceMoved != 0 && hitCollisionParts7->mPriority == -1) addPush(&movingPushMin, &movingPushMax, pushVec);
                    PlayerSphereChecker* sphereChecker11 = mSphereChecker;
                    PlayerCollisionContact* groundContact = mGroundContact;
                    s32 soundCode = sphereChecker11->getHitSoundCode(i);
                    PlayerSphereChecker* sphereChecker12 = mSphereChecker;
                    s32 wallCode = sphereChecker12->getHitWallCode(i);
                    PlayerSphereChecker* sphereChecker13 = mSphereChecker;
                    s32 floorCode = sphereChecker13->getHitFloorCode(i);
                    PlayerSphereChecker* sphereChecker14 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts13 = sphereChecker14->getHitCollisionParts(i);
                    vcall<void>(groundContact, 0x4, (s32)vector3f3, (s32)hitCollisionParts13, floorCode, depth, wallCode, soundCode);
                    PlayerSphereChecker* sphereChecker15 = mSphereChecker;
                    al::CollisionParts* hitCollisionParts19 = sphereChecker15->getHitCollisionParts(i);
                    addTouchedParts(mGroundParts, hitCollisionParts19);
                }
            }
        LD8:;
            sphereChecker16 = mSphereChecker;
            i++;
        } while ((u32)sphereChecker16->getHitNum() > (u32)i);
    }
    vector3.setAdd(pushMin, pushMax);
    *outPush = vector3;
    vector5.setAdd(movingPushMax, movingPushMin);
    *outMovingPush = vector5;
}

void PlayerCollision::checkUpperSphere(sead::Vector3f* outPush, sead::Vector3f* outMovingPush, const sead::Vector3f& center, const sead::Vector3f& sideDir)
{
    s32 work[33];
    PlayerSphereChecker* sphereChecker19;
    PlayerSphereChecker* sphereChecker20;
    al::CollisionParts* hitCollisionParts24;
    sead::Vector3f* vector3f3;
    PlayerSphereChecker* sphereChecker6;
    PlayerSphereChecker* sphereChecker7;
    al::CollisionParts* hitCollisionParts;
    PlayerSphereChecker* sphereChecker8;
    PlayerSphereChecker* sphereChecker10;
    PlayerCollisionContact* ceilingContact;
    s32 soundCode;
    PlayerSphereChecker* sphereChecker11;
    s32 wallCode;
    PlayerSphereChecker* sphereChecker12;
    PlayerSphereChecker* sphereChecker13;
    PlayerSphereChecker* sphereChecker14;
    f32 hitDepth14;
    PlayerSphereChecker* sphereChecker15;
    f32 depth;
    sead::Vector3f* hitNormal12;
    PlayerSphereChecker* sphereChecker9;
    PlayerSphereChecker* sphereChecker16;
    al::CollisionParts* hitCollisionParts12;
    PlayerSphereChecker* sphereChecker17;
    sead::Vector3f* hitPos;
    PlayerProperty* property2;
    PlayerSphereChecker* sphereChecker18;
    al::CollisionParts* hitCollisionParts18;
    PlayerSphereChecker* sphereChecker21;
    s32 z;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    f32 x = rp::getPlayerBodyRadius();
    sphereChecker->check(center, x);
    s32 i = 0;
    field<f32>(work, 0x50) = 0.0f;
    field<f32>(work, 0x54) = 0.0f;
    field<f32>(work, 0x58) = 0.0f;
    field<f32>(work, 0x5C) = 0.0f;
    field<f32>(work, 0x60) = 0.0f;
    field<f32>(work, 0x64) = 0.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x28) = 0.0f;
    field<f32>(work, 0x68) = 0.0f;
    field<f32>(work, 0x6C) = 0.0f;
    field<f32>(work, 0x70) = 0.0f;
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    if (sphereChecker2->getHitNum() != 0) {
        do {
            PlayerSphereChecker* sphereChecker3 = mSphereChecker;
            sead::Vector3f* hitNormal_ = &sphereChecker3->getHitNormal(i);
            PlayerSphereChecker* sphereChecker4 = mSphereChecker;
            sead::Vector3f* hitMovingReaction = &sphereChecker4->getHitMovingReaction(i);
            if (!(hitNormal_->x * hitMovingReaction->x + hitNormal_->y * hitMovingReaction->y + hitNormal_->z * hitMovingReaction->z > 0.0f)) {
                field<f32>(work, 0x2C) = 0.0f;
                field<f32>(work, 0x30) = 0.0f;
                field<f32>(work, 0x34) = 0.0f;
            } else {
                PlayerSphereChecker* sphereChecker5 = mSphereChecker;
                sead::Vector3f* hitMovingReaction7 = &sphereChecker5->getHitMovingReaction(i);
                s32 x9 = bits(hitMovingReaction7->x);
                z = bits(hitMovingReaction7->z);
                field<s32>(work, 0x30) = bits(hitMovingReaction7->y);
                field<s32>(work, 0x2C) = x9;
                field<s32>(work, 0x34) = z;
            }
            f32 sizeChangeRate = (f32)(u32)mSizeChangeTimer;
            if (sizeChangeRate < 0.0f) {
                sizeChangeRate = 0.0f;
            } else if (sizeChangeRate > 1.0f) {
                sizeChangeRate = 1.0f;
            }
            s32 v5 = bits(sizeChangeRate);
            if (mIsSmallBody || v5 == 0x3F800000) {
                PlayerProperty* property = mProperty;
                f32 x11 = property->mOppositeGravity.x * hitNormal_->x + property->mOppositeGravity.y * hitNormal_->y + property->mOppositeGravity.z * hitNormal_->z;
                if (x11 < 0.5f && x11 >= -0.8660254f) goto L6B;
            } else {
                sead::Vector3f* vector3f2 = &mProperty->mOppositeGravity;
                f32 x12 = vector3f2->x * hitNormal_->x + vector3f2->y * hitNormal_->y + vector3f2->z * hitNormal_->z;
                if (x12 < 0.70710677f && x12 >= -0.8660254f) goto L6B;
            }
            vector3f3 = &mProperty->mOppositeGravity;
            if (vector3f3->x * hitNormal_->x + vector3f3->y * hitNormal_->y + vector3f3->z * hitNormal_->z >= -0.8660254f) goto L147;
            sphereChecker6 = mSphereChecker;
            ((sead::Vector3f*)((s32)work + 0x38))->setMul(*hitNormal_, sphereChecker6->getHitDepth(i));
            copy<3>((void*)((s32)work + 0x14), (void*)((s32)work + 0x38));
            ((sead::Vector3f*)((s32)work + 0x38))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), *(sead::Vector3f*)((s32)work + 0x2C));
            copy<3>((void*)((s32)work + 0x74), (void*)((s32)work + 0x38));
            addPush((sead::Vector3f*)((s32)work + 0x50), (sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x74));
            sphereChecker7 = mSphereChecker;
            hitCollisionParts = sphereChecker7->getHitCollisionParts(i);
            if (hitCollisionParts && hitCollisionParts->mFramesSinceMoved != 0 && hitCollisionParts->mPriority == -1) addPush((sead::Vector3f*)((s32)work + 32), (sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0x74));
            sphereChecker8 = mSphereChecker;
            sphereChecker8->getHitNormal(i);
            sphereChecker9 = mSphereChecker;
            sphereChecker9->getHitDepth(i);
            sphereChecker10 = mSphereChecker;
            ceilingContact = mCeilingContact;
            soundCode = sphereChecker10->getHitSoundCode(i);
            sphereChecker11 = mSphereChecker;
            wallCode = sphereChecker11->getHitWallCode(i);
            sphereChecker12 = mSphereChecker;
            field<s32>(work, 0x3C) = sphereChecker12->getHitFloorCode(i);
            sphereChecker13 = mSphereChecker;
            field<s32>(work, 0x40) = (s32)sphereChecker13->getHitCollisionParts(i);
            sphereChecker14 = mSphereChecker;
            hitDepth14 = sphereChecker14->getHitDepth(i);
            sphereChecker15 = mSphereChecker;
            depth = hitDepth14;
            hitNormal12 = &sphereChecker15->getHitNormal(i);
            vcall<void>(ceilingContact, 0x4, (s32)hitNormal12, field<s32>(work, 0x40), field<s32>(work, 0x3C), depth, wallCode, soundCode);
            sphereChecker16 = mSphereChecker;
            hitCollisionParts12 = sphereChecker16->getHitCollisionParts(i);
            addTouchedParts(mCeilingParts, hitCollisionParts12);
            sphereChecker17 = mSphereChecker;
            hitPos = &sphereChecker17->getHitPos(i);
            ((sead::Vector3f*)((s32)work + 0x38))->setSub(*hitPos, mProperty->mPosition);
            property2 = mProperty;
            if (!(field<f32>(work, 0x38) * property2->mFrontVec.x + field<f32>(work, 0x3C) * property2->mFrontVec.y + field<f32>(work, 0x40) * property2->mFrontVec.z > 0.0f)) goto L147;
            sphereChecker18 = mSphereChecker;
            hitCollisionParts18 = sphereChecker18->getHitCollisionParts(i);
            addTouchedParts(mWallParts, hitCollisionParts18);
            goto L147;
        L6B:;
            sphereChecker19 = mSphereChecker;
            ((sead::Vector3f*)((s32)work + 0x44))->setMul(*hitNormal_, sphereChecker19->getHitDepth(i));
            copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x44));
            ((sead::Vector3f*)((s32)work + 0x44))->setAdd(*(sead::Vector3f*)((s32)work + 16), *(sead::Vector3f*)((s32)work + 0x2C));
            copy<3>((void*)((s32)work + 0x38), (void*)((s32)work + 0x44));
            addPush((sead::Vector3f*)((s32)work + 0x50), (sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x38));
            sphereChecker20 = mSphereChecker;
            hitCollisionParts24 = sphereChecker20->getHitCollisionParts(i);
            if (hitCollisionParts24 && hitCollisionParts24->mFramesSinceMoved != 0 && hitCollisionParts24->mPriority == -1) addPush((sead::Vector3f*)((s32)work + 32), (sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0x38));
            recordWallHit(i, sideDir);
            if (rp::isDirAgainstFront(*hitNormal_, mProperty->mFrontVec)) mIsTouchUpperFrontWall = true;
        L147:;
            sphereChecker21 = mSphereChecker;
            i++;
        } while ((u32)sphereChecker21->getHitNum() > (u32)i);
    }
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x50), *(sead::Vector3f*)((s32)work + 0x5C));
    copy<3>(outPush, work);
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 32), *(sead::Vector3f*)((s32)work + 0x68));
    copy<3>(outMovingPush, work);
}

void PlayerCollision::moveInAirNoGround()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f inertiaDir;
    sead::Vector3f velocityDir;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f moveVec;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    clearContacts();
    vector.setAdd(mProperty->mVelocity, mInertia);
    vector2 = vector;
    vector4.setAdd(vector2, mPushMin);
    vector3 = vector4;
    vector5.setAdd(vector3, mPushMax);
    moveVec = vector5;
    move(moveVec, true, 0.0f);
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&velocityDir, property->mOppositeGravity, property->mVelocity);
    if (al::normalizeOrZero(&velocityDir)) {
        velocityDir = mInertia;
        al::normalizeOrZero(&velocityDir);
    }
    inertiaDir = mInertia;
    al::normalizeOrZero(&inertiaDir);
    f32 sameDirRate = (inertiaDir.x * velocityDir.x + inertiaDir.y * velocityDir.y + inertiaDir.z * velocityDir.z + 1.0f) * 0.5f;
    f32 x38 = playerConst->getInertiaDampSameDir() * sameDirRate;
    mInertia.setMul(mInertia, x38 + playerConst->getInertiaDampOppositeDir() * (1.0f - sameDirRate));
    clearPush();
}

// Moves by one step and gathers what pushes the player out; a push by something moving counts for more than one by something at rest.
void PlayerCollision::moveStep(sead::Vector3f* pos, const sead::Vector3f& step, bool isSnapGround, f32 snapHeight, const sead::Vector3f& groundArrow, const sead::Vector3f& sideDir, bool isIgnoreGround, bool isInWater)
{
    s32 work[57];
    pos->setAdd(*pos, step);
    field<f32>(work, 0x50) = 0.0f;
    field<f32>(work, 0x54) = 0.0f;
    field<f32>(work, 0x58) = 0.0f;
    field<f32>(work, 0x68) = 0.0f;
    field<f32>(work, 0x6C) = 0.0f;
    bool isGroundHit = false;
    field<f32>(work, 0x70) = 0.0f;
    if ((isSnapGround & ~isIgnoreGround) != 0) {
        sead::Vector3f* vector3f = &mProperty->mUpVec;
        ((sead::Vector3f*)((s32)work + 0x38))->setMul(*vector3f, rp::getPlayerBodyHeight() * 0.42f);
        copy<3>(work, (void*)((s32)work + 0x38));
        ((sead::Vector3f*)((s32)work + 0x38))->setAdd(*(sead::Vector3f*)work, *pos);
        f32 x15 = field<f32>(work, 0x38);
        f32 x16 = field<f32>(work, 0x3C);
        f32 x17 = field<f32>(work, 0x40);
        field<s32>(work, 0x0) = (s32)&groundArrow;
        field<f32>(work, 0x14) = x15;
        field<f32>(work, 0x18) = x16;
        field<f32>(work, 0x1C) = x17;
        isGroundHit = checkGround((sead::Vector3f*)((s32)work + 0x50), (sead::Vector3f*)((s32)work + 0x68), *(sead::Vector3f*)((s32)work + 0x14), snapHeight, x16, *(sead::Vector3f*)field<s32>(work, 0x0));
    }
    s32 isSnapped = isSnapGround & isGroundHit;
    rp::calcPlayerLowerSpherePos((sead::Vector3f*)((s32)work + 0x44), *pos, mProperty->mUpVec);
    if (isSnapped != 0) {
        ((sead::Vector3f*)((s32)work + 0x38))->setMul(mProperty->mUpVec, 10.0f);
        copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x38));
        ((sead::Vector3f*)((s32)work + 0x44))->setAdd(*(sead::Vector3f*)((s32)work + 0x44), *(sead::Vector3f*)((s32)work + 0xC));
    }
    field<f32>(work, 0xA4) = 0.0f;
    field<f32>(work, 0xA8) = 0.0f;
    field<f32>(work, 0xAC) = 0.0f;
    field<f32>(work, 0xB0) = 0.0f;
    field<f32>(work, 0xB4) = 0.0f;
    field<f32>(work, 0xB8) = 0.0f;
    field<s32>(work, 0x0) = (s32)&sideDir;
    field<s32>(work, 0x4) = (isSnapped | isIgnoreGround) ^ 1;
    field<s32>(work, 0x8) = isInWater;
    checkLowerSphere((sead::Vector3f*)((s32)work + 0xA4), (sead::Vector3f*)((s32)work + 0xB0), *(sead::Vector3f*)((s32)work + 0x44), *(sead::Vector3f*)field<s32>(work, 0x0), field<s32>(work, 0x4), field<s32>(work, 0x8));
    calcUpperSpherePos((sead::Vector3f*)((s32)work + 0x98), *pos, isSnapGround);
    ((sead::Vector3f*)work)->setSub(*(sead::Vector3f*)((s32)work + 0x98), *(sead::Vector3f*)((s32)work + 0x44));
    sead::Vector3f* vector3f2 = &mProperty->mUpVec;
    if (field<f32>(work, 0x0) * vector3f2->x + field<f32>(work, 0x4) * vector3f2->y + field<f32>(work, 0x8) * vector3f2->z < 0.0f) copy<3>((void*)((s32)work + 0x98), (void*)((s32)work + 0x44));
    field<f32>(work, 0xBC) = 0.0f;
    field<f32>(work, 0xC0) = 0.0f;
    field<f32>(work, 0xC4) = 0.0f;
    field<f32>(work, 0xC8) = 0.0f;
    field<f32>(work, 0xCC) = 0.0f;
    field<f32>(work, 0xD0) = 0.0f;
    field<s32>(work, 0x0) = (s32)&sideDir;
    checkUpperSphere((sead::Vector3f*)((s32)work + 0xBC), (sead::Vector3f*)((s32)work + 0xC8), *(sead::Vector3f*)((s32)work + 0x98), *(sead::Vector3f*)field<s32>(work, 0x0));
    field<f32>(work, 0x5C) = 0.0f;
    field<f32>(work, 0x60) = 0.0f;
    field<f32>(work, 0x64) = 0.0f;
    field<f32>(work, 0x74) = 0.0f;
    field<f32>(work, 0x78) = 0.0f;
    field<f32>(work, 0x7C) = 0.0f;
    addPush((sead::Vector3f*)((s32)work + 0x5C), (sead::Vector3f*)((s32)work + 0x74), *(sead::Vector3f*)((s32)work + 0xA4));
    addPush((sead::Vector3f*)((s32)work + 0x5C), (sead::Vector3f*)((s32)work + 0x74), *(sead::Vector3f*)((s32)work + 0xBC));
    addPush((sead::Vector3f*)((s32)work + 0x5C), (sead::Vector3f*)((s32)work + 0x74), *(sead::Vector3f*)((s32)work + 0x50));
    field<f32>(work, 0x80) = 0.0f;
    field<f32>(work, 0x84) = 0.0f;
    field<f32>(work, 0x88) = 0.0f;
    field<f32>(work, 0x8C) = 0.0f;
    field<f32>(work, 0x90) = 0.0f;
    field<f32>(work, 0x94) = 0.0f;
    addPush((sead::Vector3f*)((s32)work + 128), (sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0xB0));
    addPush((sead::Vector3f*)((s32)work + 128), (sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0xC8));
    addPush((sead::Vector3f*)((s32)work + 128), (sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0x68));
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x5C), *(sead::Vector3f*)((s32)work + 0x74));
    copy<3>((void*)((s32)work + 32), work);
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 128), *(sead::Vector3f*)((s32)work + 0x8C));
    copy<3>((void*)((s32)work + 0x2C), work);
    if (!al::isNearZero(*(sead::Vector3f*)((s32)work + 0x2C), 0.00001f)) {
        copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x2C));
        f32 x73 = field<f32>(work, 0x2C);
        f32 x74 = field<f32>(work, 0x30);
        f32 x75 = field<f32>(work, 0x34);
        ((sead::Vector3f*)((s32)work + 0xC))->setMul(*(sead::Vector3f*)((s32)work + 0xC), 1.0f / __builtin_sqrtf(x73 * x73 + x74 * x74 + x75 * x75));
        f32 x79 = field<f32>(work, 0x2C);
        f32 x80 = field<f32>(work, 0x30);
        f32 x81 = field<f32>(work, 0x34);
        f32 movingPushDot = field<f32>(work, 0xC) * field<f32>(work, 0x20) + field<f32>(work, 0x10) * field<f32>(work, 0x24) + field<f32>(work, 0x14) * field<f32>(work, 0x28);
        if (__builtin_sqrtf(x79 * x79 + x80 * x80 + x81 * x81) > movingPushDot) {
            ((sead::Vector3f*)((s32)work + 0xD4))->setMul(*(sead::Vector3f*)((s32)work + 0xC), movingPushDot);
            copy<3>((void*)((s32)work + 0x38), (void*)((s32)work + 0xD4));
            ((sead::Vector3f*)((s32)work + 32))->setSub(*(sead::Vector3f*)((s32)work + 32), *(sead::Vector3f*)((s32)work + 0x38));
            ((sead::Vector3f*)((s32)work + 32))->setAdd(*(sead::Vector3f*)((s32)work + 32), *(sead::Vector3f*)((s32)work + 0x2C));
        }
    }
    copy<3>(&mStepPush, (void*)((s32)work + 32));
    copy<3>(&mStepMovingPush, (void*)((s32)work + 0x2C));
}

void PlayerCollision::checkGroundArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, const sead::Vector3f& basePos, f32 arrowLength, f32 snapHeight, PlayerGroundDepthList* depthList, PlayerGroundDepthList* movingDepthList)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    PlayerArrowChecker* arrowChecker = mArrowChecker;
    arrowChecker->check(start, arrow);
    PlayerArrowChecker* arrowChecker2 = mArrowChecker;
    if (arrowChecker2->getHitNum() != 0) {
        s32 hitIndex = findNearestArrowHit(start);
        PlayerArrowChecker* arrowChecker3 = mArrowChecker;
        sead::Vector3f* hitNormal = &arrowChecker3->getHitNormal(hitIndex);
        PlayerProperty* property = mProperty;
        if (property->mOppositeGravity.x * hitNormal->x + property->mOppositeGravity.y * hitNormal->y + property->mOppositeGravity.z * hitNormal->z >= 0.5f) {
            PlayerArrowChecker* arrowChecker4 = mArrowChecker;
            sead::Vector3f* vector3f = &arrowChecker4->getHitNormal(hitIndex);
            PlayerArrowChecker* arrowChecker5 = mArrowChecker;
            vector.setSub(basePos, arrowChecker5->getHitPos(hitIndex));
            f32 x13 = vector.x;
            y = vector.y;
            z = vector.z;
            vector2.x = x13;
            vector2.y = y;
            vector2.z = z;
            f32 startDot = vector3f->x * x13 + vector3f->y * y + vector3f->z * z;
            vector2.setAdd(vector2, arrow);
            f32 endDot = vector3f->x * vector2.x + vector3f->y * vector2.y + vector3f->z * vector2.z;
            f32 hitLength = -(endDot * arrowLength) / (startDot - endDot);
            if (0.0f < hitLength - 10.0f) {
                PlayerArrowChecker* arrowChecker6 = mArrowChecker;
                f32 depth = hitLength - (snapHeight + 10.0f);
                al::CollisionParts* hitCollisionParts = arrowChecker6->getHitCollisionParts(hitIndex);
                depthList->mDepths[depthList->mNum] = depth;
                depthList->mCollisionParts[depthList->mNum] = hitCollisionParts;
                depthList->mNum = (s32)depthList->mNum + 1;
                if (hitCollisionParts && hitCollisionParts->mFramesSinceMoved != 0 && hitCollisionParts->mPriority == -1) {
                    movingDepthList->mDepths[movingDepthList->mNum] = depth;
                    movingDepthList->mCollisionParts[movingDepthList->mNum] = hitCollisionParts;
                    movingDepthList->mNum = (s32)movingDepthList->mNum + 1;
                }
                PlayerArrowChecker* arrowChecker7 = mArrowChecker;
                PlayerCollisionContact* groundContact = mGroundContact;
                s32 soundCode = arrowChecker7->getHitSoundCode(hitIndex);
                PlayerArrowChecker* arrowChecker8 = mArrowChecker;
                s32 wallCode = arrowChecker8->getHitWallCode(hitIndex);
                PlayerArrowChecker* arrowChecker9 = mArrowChecker;
                s32 floorCode = arrowChecker9->getHitFloorCode(hitIndex);
                PlayerArrowChecker* arrowChecker10 = mArrowChecker;
                al::CollisionParts* collisionParts = arrowChecker10->getHitCollisionParts(hitIndex);
                PlayerArrowChecker* arrowChecker11 = mArrowChecker;
                sead::Vector3f* hitNormal12 = &arrowChecker11->getHitNormal(hitIndex);
                vcall<void>(groundContact, 0x4, (s32)hitNormal12, (s32)collisionParts, floorCode, arrowLength - depth, wallCode, soundCode);
            }
            PlayerArrowChecker* arrowChecker12 = mArrowChecker;
            al::CollisionParts* hitCollisionParts12 = arrowChecker12->getHitCollisionParts(hitIndex);
            addTouchedParts(mGroundParts, hitCollisionParts12);
        }
    }
}

void PlayerCollision::clearInertia()
{
    mInertia.x = 0.0f;
    mInertia.y = 0.0f;
    mInertia.z = 0.0f;
}

void PlayerCollision::takeOverGroundVelocity()
{
    mInertia = mGroundVelocity;
    al::verticalizeVec(&mInertia, mProperty->mOppositeGravity, mInertia);
    mGroundVelocity.x = 0.0f;
    mGroundVelocity.y = 0.0f;
    mGroundVelocity.z = 0.0f;
}

void PlayerCollision::recordWallHit(s32 index, const sead::Vector3f& sideDir)
{
    sead::Vector3f rightOffset;
    sead::Vector3f leftOffset;
    sead::Vector3f wallDir;
    PlayerSphereChecker* sphereChecker5;
    PlayerCollisionContact* frontWallContact;
    PlayerSphereChecker* sphereChecker7;
    s32 frontFloorCode;
    s32 frontWallCode;
    s32 frontSoundCode;
    PlayerSphereChecker* sphereChecker8;
    al::CollisionParts* hitCollisionParts;
    PlayerSphereChecker* sphereChecker9;
    al::CollisionParts* hitCollisionParts7;
    PlayerSphereChecker* sphereChecker6;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    sead::Vector3f* hitNormal_ = &sphereChecker->getHitNormal(index);
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    f32 hitDepth3 = sphereChecker2->getHitDepth(index);
    PlayerSphereChecker* sphereChecker3 = mSphereChecker;
    f32 depth = hitDepth3;
    s32 wallCode = sphereChecker3->getHitWallCode(index);
    PlayerSphereChecker* sphereChecker4 = mSphereChecker;
    sead::Vector3f* hitPos = &sphereChecker4->getHitPos(index);
    mFrontWallInfo->update(mProperty, *hitPos, *hitNormal_, wallCode);
    wallDir = *hitNormal_;
    al::verticalizeVec(&wallDir, mProperty->mOppositeGravity, wallDir);
    al::normalize(&wallDir);
    if (!rp::isDirAgainstFront(wallDir, mProperty->mFrontVec) || isWallBelowHit(index)) {
        if (!rp::isDirAlongFront(wallDir, mProperty->mFrontVec)) {
            if (!(sideDir.x * wallDir.x + sideDir.y * wallDir.y + sideDir.z * wallDir.z <= 0.0f)) {
                PlayerSphereChecker* sphereChecker10 = mSphereChecker;
                PlayerCollisionContact* leftWallContact = mLeftWallContact;
                s32 leftSoundCode = sphereChecker10->getHitSoundCode(index);
                PlayerSphereChecker* sphereChecker11 = mSphereChecker;
                s32 leftWallCode = sphereChecker11->getHitWallCode(index);
                PlayerSphereChecker* sphereChecker12 = mSphereChecker;
                s32 leftFloorCode = sphereChecker12->getHitFloorCode(index);
                PlayerSphereChecker* sphereChecker13 = mSphereChecker;
                al::CollisionParts* collisionParts = sphereChecker13->getHitCollisionParts(index);
                vcall<void>(leftWallContact, 0x4, (s32)hitNormal_, (s32)collisionParts, leftFloorCode, depth, leftWallCode, leftSoundCode);
                PlayerSphereChecker* sphereChecker14 = mSphereChecker;
                sead::Vector3f* hitPos7 = &sphereChecker14->getHitPos(index);
                leftOffset.setSub(*hitPos7, mProperty->mPosition);
                sead::Vector3f* vector3f2 = &mProperty->mFrontVec;
                if (leftOffset.x * vector3f2->x + leftOffset.y * vector3f2->y + leftOffset.z * vector3f2->z > 0.0f) goto L107;
            } else {
                PlayerSphereChecker* sphereChecker15 = mSphereChecker;
                PlayerCollisionContact* rightWallContact = mRightWallContact;
                s32 rightSoundCode = sphereChecker15->getHitSoundCode(index);
                PlayerSphereChecker* sphereChecker16 = mSphereChecker;
                s32 rightWallCode = sphereChecker16->getHitWallCode(index);
                PlayerSphereChecker* sphereChecker17 = mSphereChecker;
                s32 rightFloorCode = sphereChecker17->getHitFloorCode(index);
                PlayerSphereChecker* sphereChecker18 = mSphereChecker;
                al::CollisionParts* collisionParts2 = sphereChecker18->getHitCollisionParts(index);
                vcall<void>(rightWallContact, 0x4, (s32)hitNormal_, (s32)collisionParts2, rightFloorCode, depth, rightWallCode, rightSoundCode);
                PlayerSphereChecker* sphereChecker19 = mSphereChecker;
                sead::Vector3f* hitPos13 = &sphereChecker19->getHitPos(index);
                rightOffset.setSub(*hitPos13, mProperty->mPosition);
                sead::Vector3f* vector3f3 = &mProperty->mFrontVec;
                if (rightOffset.x * vector3f3->x + rightOffset.y * vector3f3->y + rightOffset.z * vector3f3->z > 0.0f) goto L107;
            }
        } else {
            PlayerSphereChecker* sphereChecker21 = mSphereChecker;
            PlayerCollisionContact* backWallContact = mBackWallContact;
            s32 backSoundCode = sphereChecker21->getHitSoundCode(index);
            PlayerSphereChecker* sphereChecker22 = mSphereChecker;
            s32 backWallCode = sphereChecker22->getHitWallCode(index);
            PlayerSphereChecker* sphereChecker23 = mSphereChecker;
            s32 backFloorCode = sphereChecker23->getHitFloorCode(index);
            PlayerSphereChecker* sphereChecker24 = mSphereChecker;
            al::CollisionParts* hitCollisionParts29 = sphereChecker24->getHitCollisionParts(index);
            vcall<void>(backWallContact, 0x4, (s32)hitNormal_, (s32)hitCollisionParts29, backFloorCode, depth, backWallCode, backSoundCode);
        }
        return;
    }
    sphereChecker5 = mSphereChecker;
    frontWallContact = mFrontWallContact;
    frontSoundCode = sphereChecker5->getHitSoundCode(index);
    sphereChecker6 = mSphereChecker;
    frontWallCode = sphereChecker6->getHitWallCode(index);
    sphereChecker7 = mSphereChecker;
    frontFloorCode = sphereChecker7->getHitFloorCode(index);
    sphereChecker8 = mSphereChecker;
    hitCollisionParts = sphereChecker8->getHitCollisionParts(index);
    vcall<void>(frontWallContact, 0x4, (s32)hitNormal_, (s32)hitCollisionParts, frontFloorCode, depth, frontWallCode, frontSoundCode);
    sphereChecker9 = mSphereChecker;
    hitCollisionParts7 = sphereChecker9->getHitCollisionParts(index);
    addTouchedParts(mFrontWallParts, hitCollisionParts7);
L107:;
    PlayerSphereChecker* sphereChecker20 = mSphereChecker;
    al::CollisionParts* hitCollisionParts23 = sphereChecker20->getHitCollisionParts(index);
    addTouchedParts(mWallParts, hitCollisionParts23);
}

void PlayerCollision::resetSmallBody()
{
    mIsSmallBody = false;
    mSizeChangeTimer = 1;
}

void PlayerCollision::moveAlongBackWall()
{
    sead::Vector3f backDir;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f moveVec;
    sead::Vector3f backMove;
    sead::Vector3f vector;
    clearContacts();
    vector2.setAdd(mProperty->mVelocity, mPushMin);
    vector3 = vector2;
    vector4.setAdd(vector3, mPushMax);
    moveVec = vector4;
    move(moveVec, false, 0.0f);
    clearPush();
    if (rp::isWallBehindPlayer(mProperty, mArrowChecker)) {
        PlayerProperty* property = mProperty;
        f32 x22 = -property->mFrontVec.y;
        f32 x23 = -property->mFrontVec.x;
        backDir.z = -property->mFrontVec.z;
        backDir.x = x23;
        backDir.y = x22;
        vector.setMul(backDir, 10.0f);
        backMove = vector;
        move(backMove, true, 0.0f);
    }
}

void PlayerCollision::moveInAir()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f inertiaDir;
    sead::Vector3f velocityDir;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f moveVec;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    clearContacts();
    vector.setAdd(mProperty->mVelocity, mInertia);
    vector2 = vector;
    vector4.setAdd(vector2, mPushMin);
    vector3 = vector4;
    vector5.setAdd(vector3, mPushMax);
    moveVec = vector5;
    move(moveVec, false, 0.0f);
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&velocityDir, property->mOppositeGravity, property->mVelocity);
    if (al::normalizeOrZero(&velocityDir)) {
        velocityDir = mInertia;
        al::normalizeOrZero(&velocityDir);
    }
    inertiaDir = mInertia;
    al::normalizeOrZero(&inertiaDir);
    f32 sameDirRate = (inertiaDir.x * velocityDir.x + inertiaDir.y * velocityDir.y + inertiaDir.z * velocityDir.z + 1.0f) * 0.5f;
    f32 x38 = playerConst->getInertiaDampSameDir() * sameDirRate;
    mInertia.setMul(mInertia, x38 + playerConst->getInertiaDampOppositeDir() * (1.0f - sameDirRate));
    clearPush();
}

PlayerCollision::PlayerCollision(PlayerCollisionPartsMtxGetter* groundMtxGetter)
{
    mProperty = NULL;
    mSphereChecker = NULL;
    unk14 = 0;
    mArrowChecker = NULL;
    mIsSmallBody = false;
    mSizeChangeTimer = 0;
    mGroundContact = new PlayerCollisionContact();
    mCeilingContact = new PlayerCollisionContact();
    mFrontWallContact = new PlayerCollisionContact();
    mBackWallContact = new PlayerCollisionContact();
    mLeftWallContact = new PlayerCollisionContact();
    mRightWallContact = new PlayerCollisionContact();
    void* p7 = operator new(4);
    if (p7) field<s32>(p7, 0x0) = (s32)groundMtxGetter;
    mGroundFollower = (PlayerGroundFollower*)p7;
    mPushMin = *&sead::Vector3f::zero;
    mPushMax = *&sead::Vector3f::zero;
    mInertia = *&sead::Vector3f::zero;
    mGroundVelocity = *&sead::Vector3f::zero;
    mGroundRotateMove = *&sead::Vector3f::zero;
    mGroundRotateAxis = *&sead::Vector3f::zero;
    void* p8 = operator new(0xC);
    if (p8) {
        field<s32>(p8, 0x0) = 0;
        field<s32>(p8, 0x4) = 0;
        field<s32>(p8, 0x8) = 0;
    }
    mGroundParts = (sead::PtrArrayImpl*)p8;
    void* p9 = operator new(0xC);
    if (p9) {
        field<s32>(p9, 0x0) = 0;
        field<s32>(p9, 0x4) = 0;
        field<s32>(p9, 0x8) = 0;
    }
    mFrontWallParts = (sead::PtrArrayImpl*)p9;
    void* p10 = operator new(0xC);
    if (p10) {
        field<s32>(p10, 0x0) = 0;
        field<s32>(p10, 0x4) = 0;
        field<s32>(p10, 0x8) = 0;
    }
    mCeilingParts = (sead::PtrArrayImpl*)p10;
    void* p11 = operator new(0xC);
    if (p11) {
        field<s32>(p11, 0x0) = 0;
        field<s32>(p11, 0x4) = 0;
        field<s32>(p11, 0x8) = 0;
    }
    mWallParts = (sead::PtrArrayImpl*)p11;
    mFrontWallInfo = new PlayerFrontWallInfo();
    mIsTouchUpperFrontWall = false;
    mStepPush = *&sead::Vector3f::zero;
    mStepMovingPush = *&sead::Vector3f::zero;
    sead::allocatePtrArrayBuffer(mGroundParts, 16, NULL, 4);
    sead::allocatePtrArrayBuffer(mFrontWallParts, 16, NULL, 4);
    sead::allocatePtrArrayBuffer(mCeilingParts, 16, NULL, 4);
    sead::allocatePtrArrayBuffer(mWallParts, 16, NULL, 4);
}

void PlayerFrontWallInfo::clear()
{
    mIsExist = false;
}

void PlayerFrontWallInfo::update(PlayerProperty* property, const sead::Vector3f& pos, const sead::Vector3f& normal, s32 wallCode)
{
    sead::Vector3f wallDir;
    sead::Vector3f dirToWall;
    sead::Vector3f vector;
    if (wallCode != 1) {
        vector.setSub(pos, property->mPosition);
        dirToWall = vector;
        al::verticalizeVec(&dirToWall, property->mOppositeGravity, dirToWall);
        if (!al::normalizeOrZero(&dirToWall) && !(dirToWall.x * property->mFrontVec.x + dirToWall.y * property->mFrontVec.y + dirToWall.z * property->mFrontVec.z <= 0.0f)) {
            f32 upDot = normal.x * property->mOppositeGravity.x + normal.y * property->mOppositeGravity.y + normal.z * property->mOppositeGravity.z;
            if (upDot <= 0.087155744f && upDot >= -0.087155744f) {
                al::verticalizeVec(&wallDir, property->mUpVec, normal);
                if (!al::normalizeOrZero(&wallDir)) {
                    f32 frontDot = wallDir.x * property->mFrontVec.x + wallDir.y * property->mFrontVec.y + wallDir.z * property->mFrontVec.z;
                    if (frontDot <= -0.5f && (!mIsExist || !(frontDot > mFrontDot))) {
                        mPosition.x = pos.x;
                        mPosition.y = pos.y;
                        mPosition.z = pos.z;
                        mNormal.x = normal.x;
                        mNormal.y = normal.y;
                        mNormal.z = normal.z;
                        mFrontDot = frontDot;
                        mIsExist = true;
                    }
                }
            }
        }
    }
}

PlayerFrontWallInfo::PlayerFrontWallInfo()
{
    mIsExist = false;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mPosition.z = sead::Vector3f::zero.z;
    mPosition.x = x;
    mPosition.y = y;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mNormal.z = sead::Vector3f::zero.z;
    mNormal.x = x2;
    mNormal.y = y2;
}

bool rp::isDirAlongFront(const sead::Vector3f& dir, const sead::Vector3f& front)
{
    return dir.x * front.x + dir.y * front.y + dir.z * front.z >= 0.70710677f ? 1 : 0;
}

bool rp::isDirAgainstFront(const sead::Vector3f& dir, const sead::Vector3f& front)
{
    return dir.x * front.x + dir.y * front.y + dir.z * front.z <= -0.70710677f ? 1 : 0;
}

// A wall that is there at the head, the middle and the feet.
bool rp::isWallBehindPlayer(PlayerProperty* property, PlayerArrowChecker* arrowChecker)
{
    sead::Vector3f backDir;
    sead::Vector3f vector;
    sead::Vector3f arrow;
    PlayerWallDirFilter playerWallDirFilter;
    f32 x = -property->mFrontVec.z;
    f32 x2 = -property->mFrontVec.y;
    backDir.x = -property->mFrontVec.x;
    backDir.y = x2;
    backDir.z = x;
    PlayerConst* playerConst = rp::getPlayerConst();
    vector.setMul(backDir, playerConst->getWallCheckLength());
    arrow = vector;
    playerWallDirFilter.mDir = &property->mFrontVec;
    field<s32>(&playerWallDirFilter, 0x0) = (s32)data_003B15DC;
    return rp::checkPlayerWallWholeBody(property, arrowChecker, arrow, &playerWallDirFilter);
}

void rp::calcPlayerLowerSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, const sead::Vector3f& up)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    vector.setMul(up, playerConst->getBodyRadius());
    vector2 = vector;
    vector3.setAdd(vector2, pos);
    f32 y = vector3.y;
    f32 z = vector3.z;
    outPos->x = vector3.x;
    outPos->y = y;
    outPos->z = z;
}

void rp::calcPlayerUpperSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, const sead::Vector3f& up)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 x = playerConst->getBodyHeight();
    PlayerConst* playerConst2 = rp::getPlayerConst();
    vector.setMul(up, x - playerConst2->getBodyRadius());
    vector2 = vector;
    vector3.setAdd(vector2, pos);
    f32 y = vector3.y;
    f32 z = vector3.z;
    outPos->x = vector3.x;
    outPos->y = y;
    outPos->z = z;
}

bool rp::checkPlayerWallWholeBody(PlayerProperty* property, PlayerArrowChecker* arrowChecker, const sead::Vector3f& arrow, PlayerWallDirFilter* filter)
{
    s32 work[18];
    PlayerConst* playerConst = rp::getPlayerConst();
    ((sead::Vector3f*)((s32)work + 0x38))->setMul(property->mUpVec, playerConst->getBodyHeight() - 20.0f);
    copy<3>(work, (void*)((s32)work + 0x38));
    ((sead::Vector3f*)((s32)work + 0x34))->setAdd(*(sead::Vector3f*)work, property->mPosition);
    copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x34));
    s32 hitNum = arrowChecker->check(*(sead::Vector3f*)((s32)work + 16), arrow);
    if (hitNum != 0) {
        hitNum = arrowChecker->getHitNum();
        if (hitNum != 0) {
            s32 headHitIndex = rp::findNearestArrowHit(arrowChecker, *(sead::Vector3f*)((s32)work + 16));
            sead::Vector3f* hitNormal = &arrowChecker->getHitNormal(headHitIndex);
            hitNum = vcall<s32>(filter, 0x0, (s32)hitNormal);
            if (hitNum != 0) {
                PlayerConst* playerConst2 = rp::getPlayerConst();
                ((sead::Vector3f*)((s32)work + 0x38))->setMul(property->mUpVec, playerConst2->getBodyHeight() * 0.5f);
                copy<3>(work, (void*)((s32)work + 0x38));
                ((sead::Vector3f*)((s32)work + 0x34))->setAdd(*(sead::Vector3f*)work, property->mPosition);
                copy<3>((void*)((s32)work + 0x1C), (void*)((s32)work + 0x34));
                hitNum = arrowChecker->check(*(sead::Vector3f*)((s32)work + 0x1C), arrow);
                if (hitNum != 0) {
                    hitNum = arrowChecker->getHitNum();
                    if (hitNum != 0) {
                        s32 middleHitIndex = rp::findNearestArrowHit(arrowChecker, *(sead::Vector3f*)((s32)work + 0x1C));
                        sead::Vector3f* hitNormal7 = &arrowChecker->getHitNormal(middleHitIndex);
                        hitNum = vcall<s32>(filter, 0x0, (s32)hitNormal7);
                        if (hitNum != 0) {
                            ((sead::Vector3f*)((s32)work + 0x34))->setMul(property->mUpVec, 20.0f);
                            copy<3>(work, (void*)((s32)work + 0x34));
                            ((sead::Vector3f*)((s32)work + 0x34))->setAdd(*(sead::Vector3f*)work, property->mPosition);
                            copy<3>((void*)((s32)work + 0x28), (void*)((s32)work + 0x34));
                            hitNum = arrowChecker->check(*(sead::Vector3f*)((s32)work + 0x28), arrow);
                            if (hitNum != 0) {
                                hitNum = arrowChecker->getHitNum();
                                if (hitNum != 0) {
                                    s32 footHitIndex = rp::findNearestArrowHit(arrowChecker, *(sead::Vector3f*)((s32)work + 0x28));
                                    sead::Vector3f* hitNormal13 = &arrowChecker->getHitNormal(footHitIndex);
                                    hitNum = vcall<s32>(filter, 0x0, (s32)hitNormal13);
                                    if (hitNum != 0) hitNum = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return hitNum;
}

f32 rp::getPlayerBodyHeight()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getBodyHeight();
}

void PlayerGroundFollower::follow(PlayerProperty* property, sead::Vector3f* outVelocity, sead::Vector3f* outRotateMove, sead::Vector3f* outRotateAxis, al::CollisionParts* ground)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Quatf quatf;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Matrix34f playerMtx;
    sead::Matrix34f moveMtx;
    sead::Vector3f vector3;
    sead::Vector3f upDir;
    sead::Vector3f worldUp;
    sead::Vector3f vector2;
    sead::Vector3f sideDir;
    sead::Matrix34f invPrevMtx;
    sead::Matrix34f matrix;
    sead::Vector3f front;
    sead::Vector3f vector;
    s32 args[] = { (s32)outRotateAxis, (s32)ground };
    f32 y;
    f32 z;
    f32 m;
    PlayerProperty* playerProperty = (PlayerProperty*)args;
    sead::Vector3f* rotateAxis = (sead::Vector3f*)field<s32>(args, 0x0);
    s32 groundParts = field<s32>(args, 0x4);
    outVelocity->x = 0.0f;
    outVelocity->y = 0.0f;
    outVelocity->z = 0.0f;
    outRotateMove->x = 0.0f;
    outRotateMove->y = 0.0f;
    outRotateMove->z = 0.0f;
    rotateAxis->x = 0.0f;
    rotateAxis->y = 0.0f;
    rotateAxis->z = 0.0f;
    if (groundParts != 0) {
        s32 v2 = unk0;
        playerProperty = (PlayerProperty*)vcall<s32>(v2, 0x0, groundParts);
        if (playerProperty) {
            crossProduct(&sideDir, &property->mUpVec, &property->mFrontVec);
            al::normalize(&sideDir);
            crossProduct(&upDir, &property->mFrontVec, &sideDir);
            al::normalize(&upDir);
            s32 v4 = unk0;
            invertMatrix(&invPrevMtx, (sead::Matrix34f*)vcall<s32>(v4, 0x4, groundParts));
            playerMtx.m[0][0] = sideDir.x;
            playerMtx.m[1][0] = sideDir.y;
            playerMtx.m[2][0] = sideDir.z;
            playerMtx.m[0][1] = upDir.x;
            playerMtx.m[1][1] = upDir.y;
            playerMtx.m[2][1] = upDir.z;
            playerMtx.m[0][2] = property->mFrontVec.x;
            playerMtx.m[1][2] = property->mFrontVec.y;
            playerMtx.m[2][2] = property->mFrontVec.z;
            playerMtx.m[0][3] = property->mPosition.x;
            playerMtx.m[1][3] = property->mPosition.y;
            playerMtx.m[2][3] = property->mPosition.z;
            s32 v7 = unk0;
            al::multMtx(&moveMtx, *(sead::Matrix34f*)vcall<s32>(v7, 0x8, groundParts), invPrevMtx);
            al::multMtx(&playerMtx, moveMtx, playerMtx);
            s32 v11 = unk0;
            s32 v12 = vcall<s32>(v11, 0x8, groundParts);
            f32 x45 = field<f32>(v12, 0xC);
            f32 x46 = field<f32>(v12, 0x1C);
            vector4.z = field<f32>(v12, 0x2C);
            vector4.x = x45;
            vector4.y = x46;
            s32 v14 = unk0;
            s32 v15 = vcall<s32>(v14, 0x4, groundParts);
            f32 x51 = field<f32>(v15, 0xC);
            f32 x52 = field<f32>(v15, 0x1C);
            vector5.z = field<f32>(v15, 0x2C);
            vector5.x = x51;
            vector5.y = x52;
            vector.setSub(vector4, vector5);
            y = vector.y;
            z = vector.z;
            outVelocity->x = vector.x;
            outVelocity->y = y;
            outVelocity->z = z;
            m = playerMtx.m[1][3];
            f32 m2 = playerMtx.m[2][3];
            vector6.x = playerMtx.m[0][3];
            vector6.y = m;
            vector6.z = m2;
            vector3.setSub(vector6, property->mPosition);
            *outRotateMove = vector3;
            outRotateMove->setSub(*outRotateMove, *outVelocity);
            al::calcMtxRotateAxis(rotateAxis, moveMtx);
            f32 m3 = playerMtx.m[0][3];
            f32 m4 = playerMtx.m[1][3];
            f32 x69 = playerMtx.m[2][3];
            vector7.x = m3;
            property->mPosition.x = m3;
            property->mPosition.y = m4;
            property->mPosition.z = x69;
            f32 m5 = playerMtx.m[1][1];
            f32 m6 = playerMtx.m[2][1];
            vector7.x = playerMtx.m[0][1];
            vector7.y = m5;
            vector7.z = m6;
            playerProperty = (PlayerProperty*)al::isNearZero(vector7, 0.001f);
            if (!playerProperty) {
                f32 m7 = playerMtx.m[1][1];
                f32 m8 = playerMtx.m[2][1];
                vector2.x = playerMtx.m[0][1];
                vector2.y = m7;
                vector2.z = m8;
                al::normalize(&vector2);
                worldUp.x = 0.0f;
                worldUp.y = 1.0f;
                worldUp.z = 0.0f;
                if (!makeVectorRotation(&quatf, &vector2, &worldUp)) {
                    makeIdentity(&matrix);
                } else {
                    makeRotation(&matrix, &quatf);
                }
                al::multMtx(&playerMtx, matrix, playerMtx);
                f32 m9 = playerMtx.m[1][2];
                f32 m10 = playerMtx.m[2][2];
                front.x = playerMtx.m[0][2];
                front.y = m9;
                front.z = m10;
                al::verticalizeVec(&front, worldUp, front);
                playerProperty = (PlayerProperty*)al::normalizeOrZero(&front);
                if (!playerProperty) {
                    property->setFrontVec(front);
                    playerProperty = property;
                    playerProperty->setUpVec(worldUp);
                }
            }
        }
    }
}

void PlayerCollision::getGroundHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mGroundContact);
}

void rp::copyPlayerCollisionHit(PlayerCollisionHit* hit, PlayerCollisionContact* contact)
{
    s32 v2 = vcall<s32>(contact, 0xC);
    s32 v4 = vcall<s32>(contact, 0x18);
    s32 v6 = vcall<s32>(contact, 0x1C);
    s32 v8 = vcall<s32>(contact, 0x20);
    s32 v9 = vcall<s32>(contact, 0x14);
    f32 x22 = field<f32>(v2, 0x4);
    f32 x21 = field<f32>(v2, 0x8);
    hit->mNormal.x = field<f32>(v2, 0x0);
    hit->mNormal.y = x22;
    hit->mCollisionParts = (al::CollisionParts*)v9;
    hit->mFloorCode = v4;
    hit->mNormal.z = x21;
    hit->mWallCode = v6;
    hit->mSoundCode = v8;
}

s32 rp::findNearestArrowHit(PlayerArrowChecker* arrowChecker, const sead::Vector3f& pos)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 nearestIndex = 0;
    vector.setSub(arrowChecker->getHitPos(nearestIndex), pos);
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    s32 i = 1;
    f32 nearestDistance = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if ((u32)arrowChecker->getHitNum() > 1) {
        do {
            vector2.setSub(arrowChecker->getHitPos(i), pos);
            f32 x11 = vector2.x;
            f32 y2 = vector2.y;
            f32 z2 = vector2.z;
            f32 distance = __builtin_sqrtf(x11 * x11 + y2 * y2 + z2 * z2);
            if (distance < nearestDistance) {
                nearestIndex = i;
                nearestDistance = distance;
            }
            i++;
        } while ((u32)arrowChecker->getHitNum() > (u32)i);
    }
    return nearestIndex;
}

PlayerCollisionContact::PlayerCollisionContact()
{
    field<s32>(this, 0x0) = (s32)data_003AE008; // its table, which stands in the code
    mIsCollided = false;
    mNormal.x = 0.0f;
    mNormal.y = 0.0f;
    mNormal.z = 0.0f;
    mDepth = 0.0f;
    mCollisionParts = NULL;
    mFloorCode = 0;
    mWallCode = 0;
    mSoundCode = 0;
}

// The average as long as all arrows meet the same thing or only moving things, else the greatest.
f32 PlayerGroundDepthList::calcDepth()
{
    PlayerGroundDepthList* self = this;
    s32 v3;
    u32 num = self->mNum;
    f32 depths = 0.0f;
    if ((s32)num != 0) {
        if (num > 1) {
            al::CollisionParts* collisionParts = self->mCollisionParts[0];
            s32 v2 = (s32)(1 & ~num) + 1;
            for (s32 v = 1; (u32)v < (u32)v2; v++) {
                if (self->mCollisionParts[v] != collisionParts) goto L22;
            }
            v3 = v2;
            if ((u32)v2 >= num) goto L2D;
            for (;;) {
                f32* p = &self->mDepths[v3];
                if ((u32)bits(p[5]) != (u32)(s32)collisionParts || (u32)bits(p[6]) != (u32)(s32)collisionParts) break;
                v3 += 2;
                if (num <= (u32)v3) goto L2D;
            }
        L22:;
            s32 i = 0;
            if ((s32)num != 0) {
                while (self->mCollisionParts[i]->mFramesSinceMoved != 0) {
                    i++;
                    if (num <= (u32)i) goto L2D;
                }
                if ((s32)num == 0) return depths;
                depths = self->mDepths[0];
                if (num <= 1) return depths;
                if ((s32)(num & 1) == 0) {
                    f32 depths2 = self->mDepths[1];
                    self = (PlayerGroundDepthList*)&self->mDepths[1];
                    if (depths2 > depths) depths = depths2;
                }
                s32 v4 = (s32)((s32)num - 1) >> 1;
                if (v4 == 0) return depths;
                do {
                    f32 depths3 = self->mDepths[1];
                    if (depths3 > depths) depths = depths3;
                    f32 depths4 = self->mDepths[2];
                    self = (PlayerGroundDepthList*)&self->mDepths[2];
                    if (depths4 > depths) depths = depths4;
                    v4--;
                } while (v4 != 0);
                return depths;
            }
        }
    L2D:;
        f32 x = depths;
        if ((s32)num != 0) {
            s32 v5 = (s32)((u8*)self + -0x4);
            if ((s32)(num & 1) != 0) {
                v5 += 4;
                x = field<f32>(v5, 0x0) + x;
            }
            s32 v6 = num >> 1;
            if (v6 != 0) {
                do {
                    f32 x2 = field<f32>(v5, 0x4);
                    v5 += 8;
                    v6--;
                    x = x2 + x;
                    depths = field<f32>(v5, 0x0) + depths;
                } while (v6 != 0);
            }
            x += depths;
        }
        depths = 1.0f / (f32)(u32)num * x;
    }
    return depths;
}

f32 rp::getPlayerBodyRadius()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getBodyRadius();
}

void PlayerCollision::addTouchedParts(sead::PtrArrayImpl* array, al::CollisionParts* collisionParts)
{
    s32 i = 0;
    if (array->mPtrNum > 0) {
        while (al::compareAddress(array->mPtrs[i], collisionParts) != 0) {
            i++;
            if (array->mPtrNum <= i) goto L12;
        }
        if (array->mPtrs[i]) return;
    }
L12:;
    s32 ptrNum = array->mPtrNum;
    if (ptrNum < array->mPtrNumMax) {
        array->mPtrs[ptrNum] = collisionParts;
        array->mPtrNum++;
    }
}

void PlayerCollision::push(const sead::Vector3f& pushVec)
{
    addPush(&mPushMin, &mPushMax, pushVec);
}

void PlayerCollision::addPush(sead::Vector3f* pushMin, sead::Vector3f* pushMax, const sead::Vector3f& pushVec)
{
    f32 x = pushMin->x;
    f32 x2 = pushVec.x;
    if (x > x2) x = x2;
    pushMin->x = x;
    f32 y = pushMin->y;
    f32 y2 = pushVec.y;
    if (y > y2) y = y2;
    pushMin->y = y;
    f32 z = pushMin->z;
    f32 z2 = pushVec.z;
    if (z > z2) z = z2;
    pushMin->z = z;
    f32 x3 = pushMax->x;
    f32 x4 = pushVec.x;
    if (!(x3 > x4)) x3 = x4;
    pushMax->x = x3;
    f32 y3 = pushMax->y;
    f32 y4 = pushVec.y;
    if (!(y3 > y4)) y3 = y4;
    pushMax->y = y3;
    f32 z3 = pushMax->z;
    f32 z4 = pushVec.z;
    if (!(z3 > z4)) z3 = z4;
    pushMax->z = z3;
}

// Goes in steps of 27 units at most, so that nothing is passed through.
void PlayerCollision::move(const sead::Vector3f& moveVec, bool isIgnoreGround, f32 snapHeight)
{
    sead::Vector3f vector3;
    sead::Vector3f planePos;
    sead::Vector3f vector2;
    sead::Vector3f planeNormal;
    sead::Vector3f pos;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    sead::Vector3f groundArrow;
    sead::Vector3f step;
    sead::Vector3f pushStep;
    s32 isStartInWater;
    f32 z;
    u32 sizeChangeTimer = mSizeChangeTimer;
    if ((s32)sizeChangeTimer != 0) mSizeChangeTimer = (s32)sizeChangeTimer - 1;
    PlayerProperty* property = mProperty;
    f32 x = property->mPosition.x;
    f32 y = property->mPosition.y;
    pos.z = property->mPosition.z;
    pos.x = x;
    pos.y = y;
    bool isInWaterArea = al::isInWater(mProperty->mPosition);
    if (isInWaterArea) {
        PlayerProperty* property2 = mProperty;
        if (property2->mFrontVec.x * property2->mVelocity.x + property2->mFrontVec.y * property2->mVelocity.y + property2->mFrontVec.z * property2->mVelocity.z < 5.0f) {
            isStartInWater = 1;
            goto L25;
        }
    }
    isStartInWater = 0;
L25:;
    f32 x6 = moveVec.x;
    f32 y2 = moveVec.y;
    z = moveVec.z;
    f32 z2 = moveVec.z;
    step.x = moveVec.x;
    s32 stepNum = toUInt(__builtin_sqrtf(x6 * x6 + y2 * y2 + z * z) * 0.037037037f) + 1;
    step.y = y2;
    step.z = z2;
    step.setMul(step, 1.0f / (f32)(u32)stepNum);
    PlayerProperty* property3 = mProperty;
    f32 x10 = property3->mUpVec.x;
    f32 y3 = property3->mUpVec.y;
    groundArrow.z = property3->mUpVec.z;
    groundArrow.x = x10;
    groundArrow.y = y3;
    groundArrow.setMul(groundArrow, -10.0f - (rp::getPlayerBodyHeight() * 0.42f + snapHeight));
    PlayerProperty* property4 = mProperty;
    crossProduct(&sideDir, &property4->mFrontVec, &property4->mUpVec);
    al::normalize(&sideDir);
    s32 isSnapGround = snapHeight != 0.0f ? 1 : 0;
    for (s32 i = 0; (u32)i < (u32)stepNum; i++) {
        moveStep(&pos, step, isSnapGround, snapHeight, groundArrow, sideDir, isIgnoreGround, isStartInWater);
        f32 x29 = mStepPush.x;
        f32 y4 = mStepPush.y;
        f32 z3 = mStepPush.z;
        f32 pushSquareLength = x29 * x29 + y4 * y4 + z3 * z3;
        if (pushSquareLength <= 729.0f) {
            pos.setAdd(pos, mStepPush);
        } else {
            f32 y5 = mStepPush.y;
            f32 z4 = mStepPush.z;
            pushStep.x = mStepPush.x;
            pushStep.y = y5;
            pushStep.z = z4;
            s32 pushStepNum = toUInt(__builtin_sqrtf(pushSquareLength) * 0.037037037f) + 1;
            pushStep.setMul(pushStep, 1.0f / (f32)(u32)pushStepNum);
            for (s32 j = 0; (u32)pushStepNum > (u32)j; j++) {
                moveStep(&pos, pushStep, isSnapGround, snapHeight, groundArrow, sideDir, isIgnoreGround, isStartInWater);
                pos.setAdd(pos, mStepMovingPush);
            }
        }
    }
    mProperty->mPosition = pos;
    al::AreaObj* areaObj = al::findAreaObj("PlayerRestrictedPlane", mProperty->mPosition);
    if (areaObj) {
        sead::Matrix34f* matrix34f = &areaObj->mBaseMtx;
        planeNormal.x = areaObj->mBaseMtx.m[0][1];
        planeNormal.y = areaObj->mBaseMtx.m[1][1];
        planeNormal.z = areaObj->mBaseMtx.m[2][1];
        areaObj = (al::AreaObj*)al::normalizeOrZero(&planeNormal);
        if (!areaObj) {
            planePos.x = matrix34f->m[0][3];
            planePos.y = matrix34f->m[1][3];
            planePos.z = matrix34f->m[2][3];
            vector2.setSub(mProperty->mPosition, planePos);
            PlayerProperty* property5 = mProperty;
            vector3.setMul(planeNormal, vector2.x * planeNormal.x + vector2.y * planeNormal.y + vector2.z * planeNormal.z);
            vector = vector3;
            areaObj = (al::AreaObj*)property5;
            ((sead::Vector3f*)areaObj)->setSub(property5->mPosition, vector);
        }
    }
}

void PlayerCollision::moveNoCollision()
{
    clearContacts();
    PlayerProperty* property = mProperty;
    property->mPosition.setAdd(property->mPosition, property->mVelocity);
    clearPush();
}

void PlayerCollision::clearPush()
{
    mPushMin.x = 0.0f;
    mPushMin.y = 0.0f;
    mPushMin.z = 0.0f;
    mPushMax.x = 0.0f;
    mPushMax.y = 0.0f;
    mPushMax.z = 0.0f;
}

void PlayerCollision::clear()
{
    clearContacts();
}

void PlayerCollision::clearContacts()
{
    PlayerCollisionContact* groundContact = mGroundContact;
    vcall<void>(groundContact, 0x0);
    PlayerCollisionContact* ceilingContact = mCeilingContact;
    vcall<void>(ceilingContact, 0x0);
    PlayerCollisionContact* frontWallContact = mFrontWallContact;
    vcall<void>(frontWallContact, 0x0);
    PlayerCollisionContact* backWallContact = mBackWallContact;
    vcall<void>(backWallContact, 0x0);
    PlayerCollisionContact* leftWallContact = mLeftWallContact;
    vcall<void>(leftWallContact, 0x0);
    PlayerCollisionContact* rightWallContact = mRightWallContact;
    vcall<void>(rightWallContact, 0x0);
    mGroundParts->mPtrNum = 0;
    mFrontWallParts->mPtrNum = 0;
    mCeilingParts->mPtrNum = 0;
    mWallParts->mPtrNum = 0;
    mFrontWallInfo->clear();
    mIsTouchUpperFrontWall = false;
}

void al::calcMtxRotateAxis(sead::Vector3f* outAxis, const sead::Matrix34f& mtx)
{
    f32 x = mtx.m[0][2] - mtx.m[2][0];
    f32 x2 = mtx.m[1][0] - mtx.m[0][1];
    outAxis->x = mtx.m[2][1] - mtx.m[1][2];
    outAxis->y = x;
    outAxis->z = x2;
    al::normalizeOrZero(outAxis);
}

void PlayerCollision::calcUpperSpherePos(sead::Vector3f* outPos, const sead::Vector3f& pos, bool isSnapGround)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f lowerSpherePos;
    sead::Vector3f vector;
    rp::calcPlayerUpperSpherePos(outPos, pos, mProperty->mUpVec);
    f32 smallRate = (f32)(u32)mSizeChangeTimer;
    if (smallRate < 0.0f) {
        smallRate = 0.0f;
    } else if (smallRate > 1.0f) {
        smallRate = 1.0f;
    }
    sead::Vector3f* isSmallBody = (sead::Vector3f*)mIsSmallBody;
    if (isSmallBody) smallRate = 1.0f;
    if (smallRate > 0.0f) {
        rp::calcPlayerLowerSpherePos(&lowerSpherePos, pos, mProperty->mUpVec);
        if (isSnapGround) {
            vector.setMul(mProperty->mUpVec, 10.0f);
            vector2 = vector;
            lowerSpherePos.setAdd(lowerSpherePos, vector2);
        }
        outPos->setMul(*outPos, 1.0f - smallRate);
        vector4.setMul(lowerSpherePos, smallRate);
        vector3 = vector4;
        isSmallBody = outPos;
        isSmallBody->setAdd(*outPos, vector3);
    }
}

bool PlayerCollision::isTouchCeiling()
{
    PlayerCollisionContact* ceilingContact = mCeilingContact;
    return vcall<bool>(ceilingContact, 0x8);
}

bool PlayerCollision::isTouchBackWall()
{
    PlayerCollisionContact* backWallContact = mBackWallContact;
    return vcall<bool>(backWallContact, 0x8);
}

bool PlayerCollision::isTouchLeftWall()
{
    PlayerCollisionContact* leftWallContact = mLeftWallContact;
    return vcall<bool>(leftWallContact, 0x8);
}

// Looks for the wall again a little lower than where the sphere touched it.
bool PlayerCollision::isWallBelowHit(s32 index)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f normal;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f pos;
    sead::Vector3f vector;
    PlayerSphereChecker* sphereChecker = mSphereChecker;
    sead::Vector3f* hitPos = &sphereChecker->getHitPos(index);
    f32 x = hitPos->x;
    f32 y = hitPos->y;
    pos.z = hitPos->z;
    pos.x = x;
    pos.y = y;
    PlayerSphereChecker* sphereChecker2 = mSphereChecker;
    sead::Vector3f* hitNormal = &sphereChecker2->getHitNormal(index);
    f32 x2 = hitNormal->x;
    f32 y2 = hitNormal->y;
    normal.z = hitNormal->z;
    normal.x = x2;
    normal.y = y2;
    vector.setMul(normal, 10.0f);
    arrow = vector;
    vector4.setMul(normal, 5.0f);
    vector3 = vector4;
    vector5.setSub(pos, vector3);
    vector2 = vector5;
    vector6.setAdd(vector2, mProperty->mGravity);
    start = vector6;
    s32 isHit = al::checkStrikeArrow(start, arrow, NULL, NULL);
    if (isHit != 0) isHit = 1;
    return isHit;
}

bool PlayerCollision::isTouchFrontWall()
{
    PlayerCollisionContact* frontWallContact = mFrontWallContact;
    return vcall<bool>(frontWallContact, 0x8);
}

bool PlayerCollision::isTouchRightWall()
{
    PlayerCollisionContact* rightWallContact = mRightWallContact;
    return vcall<bool>(rightWallContact, 0x8);
}

void PlayerCollision::getCeilingHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mCeilingContact);
}

void PlayerCollision::getBackWallHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mBackWallContact);
}

void PlayerCollision::getLeftWallHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mLeftWallContact);
}

void PlayerCollision::getFrontWallHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mFrontWallContact);
}

void PlayerCollision::getRightWallHit(PlayerCollisionHit* hit)
{
    rp::copyPlayerCollisionHit(hit, mRightWallContact);
}

bool PlayerCollision::isTouchUpperFrontWall()
{
    return mIsTouchUpperFrontWall;
}

s32 PlayerCollision::findNearestArrowHit(const sead::Vector3f& pos)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerArrowChecker* arrowChecker4;
    s32 v = 0;
    PlayerArrowChecker* arrowChecker = mArrowChecker;
    vector.setSub(arrowChecker->getHitPos(v), pos);
    f32 x5 = vector.x;
    f32 y = vector.y;
    s32 i = 1;
    f32 z = vector.z;
    PlayerArrowChecker* arrowChecker2 = mArrowChecker;
    f32 x6 = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if ((u32)arrowChecker2->getHitNum() > 1) {
        do {
            PlayerArrowChecker* arrowChecker3 = mArrowChecker;
            vector2.setSub(arrowChecker3->getHitPos(i), pos);
            f32 x11 = vector2.x;
            f32 y2 = vector2.y;
            f32 z2 = vector2.z;
            arrowChecker4 = mArrowChecker;
            f32 x12 = __builtin_sqrtf(x11 * x11 + y2 * y2 + z2 * z2);
            if (x12 < x6) {
                v = i;
                x6 = x12;
            }
            i++;
        } while ((u32)arrowChecker4->getHitNum() > (u32)i);
    }
    return v;
}

bool PlayerCollision::isOnGround()
{
    PlayerCollisionContact* groundContact = mGroundContact;
    return vcall<bool>(groundContact, 0x8);
}

bool PlayerWallDirFilter::isPass(const sead::Vector3f& normal)
{
    sead::Vector3f* dir = mDir;
    return normal.x * dir->x + normal.y * dir->y + normal.z * dir->z >= 0.70710677f ? 1 : 0;
}
