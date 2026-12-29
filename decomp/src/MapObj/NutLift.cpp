#include "MapObj/NutLift.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/NutLiftNrvMove.hpp"
#include "Library/Nerve/NutLiftNrvSwitchWait.hpp"
#include "Library/Nerve/PatanBoardNrvHide.hpp"
#include "Library/Nerve/PatanBoardNrvOpenStart.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/PatanBoard.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BEB8C;
extern s32 data_003BEB90;

void PatanBoard::startBySwitch()
{
    if (!al::isNerve(this, &sPatanBoardNrvHide)) return;
    al::setNerve(this, &sPatanBoardNrvOpenStart);
    updatePose(mOpenAxis, mOpenPivot, mOpenAngle);
    appear();
}

void PatanBoard::killAll()
{
    PatanBoard* self = this;
    do {
        self->kill();
        al::tryOffStageSwitchA(&((al::IUseStageSwitch&)*self));
        al::setNerve(self, &sPatanBoardNrvHide);
        self = self->mNextBoard;
    } while (self);
}

bool NutLift::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f touchTrans;
    bool isFloorTouch = al::isMsgPlayerFloorTouch(msg);
    if (isFloorTouch) {
        if (!al::isMySensor(self, this)) {
            sead::Vector3f* actorTrans = &al::getActorTrans(self);
            touchTrans.x = actorTrans->x;
            touchTrans.y = actorTrans->y;
            touchTrans.z = actorTrans->z;
        } else {
            touchTrans = other->mPosition;
        }
        al::calcTransLocalOffset(&mTouchPos, this, touchTrans);
        isFloorTouch = true;
        mIsPlayerOn = isFloorTouch;
    }
    return isFloorTouch;
}

void NutLift::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    f32 x13 = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = x13;
    mInitQuat.y = y;
    mInitQuat.z = z;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x14 = trans->x;
    f32 y2 = trans->y;
    mInitTrans.z = trans->z;
    mInitTrans.x = x14;
    mInitTrans.y = y2;
    sead::Vector3f* trans2 = &al::getTrans(this);
    f32 x15 = trans2->x;
    f32 y3 = trans2->y;
    mTouchPos.z = trans2->z;
    mTouchPos.x = x15;
    mTouchPos.y = y3;
    sead::Vector3f* trans3 = &al::getTrans(this);
    f32 x16 = trans3->x;
    f32 y4 = trans3->y;
    mPrevTouchPos.z = trans3->z;
    mPrevTouchPos.x = x16;
    mPrevTouchPos.y = y4;
    al::calcUpDirByQuat(&mUpDir, this);
    al::initNerve(this, &sNutLiftNrvSwitchWait, 0);
    al::tryGetArg0(&mMoveDistance, info);
    mMaxRotateDegree = mMoveDistance * 0.18f;
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v14 = data_003BEB90;
    functor.mFunction = data_003BEB8C;
    functor.mFunctionAdjustment = v14;
    field<s32>(&functor, 0x0) = (s32)data_003D5E0C;
    functor.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functor) && al::isNerve(this, &sNutLiftNrvSwitchWait)) al::setNerve(this, &sNutLiftNrvMove);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void NutLift::control()
{
    mPrevTouchPos = mTouchPos;
    mIsPlayerOnPrev = mIsPlayerOn;
    mIsPlayerOn = false;

    // It turns back by itself.
    f32 prevRotateDegree = mRotateDegree;
    f32 rotateSpeed = mRotateSpeed - 0.1f;
    mRotateDegree = prevRotateDegree + rotateSpeed;
    mRotateSpeed = rotateSpeed * 0.95f;
    if (mRotateDegree < 0.0f) {
        mRotateDegree = 0.0f;
        if (mRotateSpeed > -0.5f) {
            mRotateSpeed = 0.0f;
        } else {
            mRotateSpeed *= -0.5f;
            al::startHitReaction(this, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
        }
    }
    if (mRotateDegree > mMaxRotateDegree) {
        mRotateDegree = mMaxRotateDegree;
        if (prevRotateDegree < mMaxRotateDegree) al::startHitReaction(this, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
    }

    al::setQuatRotatedYDirDegree(this, mInitQuat, al::modf(360.0f - mRotateDegree, 360.0f));
    al::setTrans(this, mInitTrans);
    al::moveTransLocalAxis(this, 1, mRotateDegree * mMoveDistance / mMaxRotateDegree);
}

void NutLiftNrvMove::execute(al::NerveKeeper* a1)
{
    ((NutLift*)a1->mHost)->exeMove();
}

NutLift::NutLift(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    f32 x8 = flt((s32)data_004305D8);
    f32 x9 = data_004305DC;
    mUpDir.x = sead::Vector3f::ey.x;
    mUpDir.y = x8;
    mUpDir.z = x9;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mPrevTouchPos.x = sead::Vector3f::zero.x;
    mPrevTouchPos.y = y2;
    mPrevTouchPos.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mTouchPos.x = sead::Vector3f::zero.x;
    mTouchPos.y = y3;
    mTouchPos.z = z3;
    mIsPlayerOn = false;
    mIsPlayerOnPrev = false;
    mRotateDegree = 0.0f;
    mRotateSpeed = 0.0f;
    mMoveDistance = 1000.0f;
    mMaxRotateDegree = 180.0f;
}

void NutLiftNrvSwitchWait::execute(al::NerveKeeper* a1)
{

}
