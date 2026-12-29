#include "Library/Movement/WalkAndTurnToDirection.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void al::walkAndTurnToDirection(al::LiveActor* actor, sead::Vector3f* front, const sead::Vector3f& direction, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree)
{
    sead::Vector3f moveFront;
    sead::Vector3f turnedFront;
    sead::Vector3f moveDir;
    sead::Vector3f* currentFront = &al::getFront(actor);
    f32 frontX = currentFront->x;
    f32 frontY = currentFront->y;
    turnedFront.z = currentFront->z;
    turnedFront.x = frontX;
    turnedFront.y = frontY;
    f32 cosLimit = cosF(turnSpeedDegree * 0.017453292f);
    al::turnVecToVecCosOnPlane(&turnedFront, direction, al::getGravity(actor), cosLimit);
    al::rotateVecToVec(front, front, &turnedFront, turnSpeedDegree);
    sead::Vector3f* newFront = &al::getFront(actor);
    f32 newFrontX = newFront->x;
    f32 newFrontY = newFront->y;
    moveFront.z = newFront->z;
    moveFront.x = newFrontX;
    moveFront.y = newFrontY;
    al::verticalizeVec(&moveFront, al::getGravity(actor), moveFront);
    al::normalize(&moveFront);
    al::tryNormalize(&moveDir, moveFront);
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocityPtr->setMulAdd(moveAccel, moveDir, *velocityPtr);
    al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr2 = (sead::Vector3f*)vcall<s32>(poseKeeper2, 0x20, moveAccel);
    velocityPtr2->setMulAdd(gravity, al::getGravity(actor), *velocityPtr2);
    al::ActorPoseKeeperBase* poseKeeper3 = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr3 = (sead::Vector3f*)vcall<s32>(poseKeeper3, 0x20, gravity);
    velocityPtr3->setMul(*velocityPtr3, moveFriction);
}
