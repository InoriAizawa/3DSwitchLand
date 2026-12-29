#include "Player/PlayerFireBall.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedCeiling.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/PlayerFireBallNrvMove.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PlayerFireBall::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isMsg44(msg);
    if (v) {
        al::startNerveAction(this, "Dead");
        v = true;
    }
    return v;
}

void PlayerFireBall::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sPlayerFireBallNrvMove) || al::isLessStep(this, 1) || !al::sendMsgPlayerFireBallAttack(other, self)) return;
    al::startNerveAction(this, "DeadNoEffect");
}

void PlayerFireBall::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Move", &sPlayerFireBallNerveActionCollector, 0);
    al::initActorWithArchiveName(this, info, "MarioFireBall", NULL);
    makeActorDead();
}

// Starts at the player's right hand; if a wall is in between, on this side of it. It flies straight on until it first touches something.
void PlayerFireBall::shoot()
{
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f frontDir;
    sead::Matrix34f matrix2;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Vector3f sideDir;
    sead::Matrix34f matrix;
    sead::Vector3f handPos;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f velocity;
    sead::Vector3f hitPos;
    sead::Vector3f vector;
    al::calcJointPos(&handPos, mPlayerModel, "HandR");
    PlayerProperty* property = mProperty;
    f32 y = property->mFrontVec.y;
    f32 z = property->mFrontVec.z;
    front.x = property->mFrontVec.x;
    front.y = y;
    front.z = z;
    PlayerProperty* property2 = mProperty;
    f32 y2 = property2->mOppositeGravity.y;
    f32 z2 = property2->mOppositeGravity.z;
    up.x = property2->mOppositeGravity.x;
    up.y = y2;
    up.z = z2;
    al::Triangle triangle;
    vector3.setMul(front, 80.0f);
    arrow = vector3;
    vector7.setMul(front, 80.0f);
    vector4 = vector7;
    vector10.setSub(handPos, vector4);
    start = vector10;
    if (al::getFirstPolyOnArrow(&hitPos, &triangle, start, arrow, NULL, NULL)) {
        sead::Vector3f* vector3f = &triangle.getNormal(0);
        vector2.setMul(*vector3f, al::getSensorRadius(this));
        vector13 = vector2;
        vector6.setAdd(hitPos, vector13);
        handPos = vector6;
    }
    crossProduct(&sideDir, &up, &front);
    al::normalize(&sideDir);
    crossProduct(&frontDir, &sideDir, &up);
    makeIdentity(&matrix);
    matrix2.m[0][0] = sideDir.x;
    matrix2.m[1][0] = sideDir.y;
    matrix2.m[2][0] = sideDir.z;
    matrix2.m[0][1] = up.x;
    matrix2.m[1][1] = up.y;
    matrix2.m[2][1] = up.z;
    matrix2.m[0][2] = frontDir.x;
    matrix2.m[1][2] = frontDir.y;
    matrix2.m[2][2] = frontDir.z;
    matrix2.m[0][3] = handPos.x;
    matrix2.m[1][3] = handPos.y;
    matrix2.m[2][3] = handPos.z;
    al::updatePoseMtx(this, &matrix2);
    if (!al::isInWater(handPos)) {
        vector.setMul(frontDir, 45.0f);
        vector9 = vector;
        vector5.setMul(up, -30.0f);
        vector15 = vector5;
        vector8.setAdd(vector9, vector15);
        velocity = vector8;
        mIsInWater = false;
    } else {
        vector11.setMul(frontDir, 33.0f);
        vector17 = vector11;
        vector14.setMul(up, -20.0f);
        vector12 = vector14;
        vector16.setAdd(vector17, vector12);
        velocity = vector16;
        mIsInWater = true;
    }
    al::setVelocity(this, velocity);
    al::startNerveAction(this, "Move");
    mMoveStep = 0;
    makeActorAppeared();
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePmShootFire");
    al::tryStartAction(this, "Shot");
    mIsApplyGravity = false;
}

void PlayerFireBallNrvMove::execute(al::NerveKeeper* a1)
{
    ((PlayerFireBall*)a1->mHost)->exeMove();
}

PlayerFireBall::PlayerFireBall(const sead::SafeString& name, PlayerProperty* property, al::LiveActor* playerModel, const al::ActorInitInfo& info)
    : al::MapObjActor(name)
{
    mMoveStep = 0;
    mProperty = property;
    mPlayerModel = playerModel;
    mIsApplyGravity = true;
    mIsInWater = false;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mWaterSurfacePos.x = sead::Vector3f::zero.x;
    mWaterSurfacePos.y = y;
    mWaterSurfacePos.z = z;
    al::initCreateActorNoPlacementInfo(this, info);
}

bool al::isMsg44(u32 msg)
{
    return (s32)msg == 0x2C ? 1 : 0;
}

void al::initCreateActorNoPlacementInfo(al::LiveActor* a1, const al::ActorInitInfo& a2)
{
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    actorInitInfo.initViewIdHost(&byamlIter, a2);
    a1->init(actorInitInfo);
}

const char* PlayerFireBallNrvMove::vf08()
{
    return "Move";
}
