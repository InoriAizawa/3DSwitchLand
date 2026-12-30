#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/WalkerStateAttack.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BlockStateCoinRandom10NrvReaction.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

WalkerStateAttackParam::WalkerStateAttackParam()
    : mEndActionName("Wait")
{
    mJumpPower = 20.0f;
    mEndStep = 0x1E;
}

WalkerStateAttackParam::~WalkerStateAttackParam()
{

}

WalkerStateWanderParam::WalkerStateWanderParam(s32 waitTime, s32 walkTime, const char* walkActionName, f32 walkAccel, f32 turnSpeedDegree, f32 nearTargetDistance, const char* waitActionName)
    : mWalkActionName(walkActionName), mWaitActionName(waitActionName)
{
    mWaitTime = waitTime;
    mWalkTime = walkTime;
    mWalkAccel = walkAccel;
    mTurnSpeedDegree = turnSpeedDegree;
    mNearTargetDistance = nearTargetDistance;
}

WalkerStateWanderParam::~WalkerStateWanderParam()
{

}

void BlockStateCoinRandom10::appearCoin()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x3 = al::getRandom(0.0f, 360.0f) * 0.017453292f;
    f32 x7 = cosF(x3);
    f32 x8 = sinF(x3);
    vector5.x = x7;
    vector5.y = 0.0f;
    vector5.z = x8;
    f32 x14 = al::getRandom(8.0f, 10.0f);
    f32 x17 = al::getRandom(30.0f, 35.0f);
    vector5.setMul(vector5, x14);
    vector.setMul(sead::Vector3f::ey, x17);
    vector4 = vector;
    vector5.setAdd(vector5, vector4);
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    vector3.x = 0.0f;
    vector3.y = 150.0f;
    vector3.z = 0.0f;
    vector6.setAdd(*vector3f, vector3);
    vector2 = vector6;
    rp::appearPopCoin(mActor, vector2, vector5);
    mCoinNum++;
}

bool BlockStateCoinRandom10::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 v3;
    al::LiveActor* actor;
    const char* p;
    s32 v7;
    if (al::isNerve((al::LiveActor*)this, &sBlockStateCoinRandom10NrvReaction)) {
        if (al::isGreaterStep((al::IUseNerve*)this, mHitInterval)) {
            s32 maxCoinNum = mMaxCoinNum;
            if (maxCoinNum >= 0) {
                if (mTimer > 0x4B) {
                    v3 = 0;
                    goto L19;
                }
                if (mCoinNum >= maxCoinNum) return false;
            }
            v3 = 1;
        L19:;
            if (v3 != 0) goto L1B;
        }
        return false;
    }
L1B:;
    if (rp::isMsgHipDrop5Or8(msg) && al::isExistAction(mActor, "ReactionHipDrop")) {
        actor = mActor;
        p = "ReactionHipDrop";
    } else {
        actor = mActor;
        p = "Reaction";
    }
    al::tryStartAction(actor, p);
    if (al::isMsgPlayerTailAttack(msg)) {
        v7 = 7;
    } else {
        v7 = 3;
    }
    mHitInterval = v7;
    appearCoin();
    rp::tryStartHitReactionByTailAttack(msg, self, other);
    al::setNerve((al::LiveActor*)this, &sBlockStateCoinRandom10NrvReaction);
    return true;
}
