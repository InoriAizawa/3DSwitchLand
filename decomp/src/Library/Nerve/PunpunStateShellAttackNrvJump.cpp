#include "Library/Nerve/PunpunStateShellAttackNrvJump.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvAirWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PunpunStateShellAttackNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f newTrans;
    sead::Vector3f vector4;
    sead::Vector3f targetPos;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 rate;
    f32 y;
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mShell, "Jump");
        sead::Vector3f* vector3f = &al::getTrans(host->mPunpun);
        f32 x9 = vector3f->x;
        y = vector3f->y;
        host->mStartTrans.z = vector3f->z;
        host->mStartTrans.x = x9;
        host->mStartTrans.y = y;
        host->mJumpStep = 0;
    }
    if (host->mTrampleInvalidTimer <= 0) host->mJumpStep++;
    if (!host->mIsUsePoints) {
        sead::Vector3f* vector3f2 = &rp::getPlayerTrans();
        f32 x10 = vector3f2->x;
        f32 y2 = vector3f2->y;
        host->mTarget.z = vector3f2->z;
        host->mTarget.x = x10;
        host->mTarget.y = y2;
    }
    f32 y3 = host->mTarget.y;
    z = host->mTarget.z;
    targetPos.x = host->mTarget.x;
    targetPos.y = y3;
    targetPos.z = z;
    f32 targetY = host->mStartTrans.y + *host->mParam->mJumpHeight;
    targetPos.y = targetY;
    f32 x12 = targetPos.x - host->mStartTrans.x;
    f32 x13 = targetY - host->mStartTrans.y;
    f32 x14 = z - host->mStartTrans.z;
    s32 jumpFrame = toInt(__builtin_sqrtf(x12 * x12 + x13 * x13 + x14 * x14) / *host->mParam->mMoveSpeed);
    s32 jumpStep = host->mJumpStep;
    if (jumpFrame > 0) {
        rate = (f32)jumpStep / (f32)jumpFrame;
        if (rate < 0.0f) {
            rate = 0.0f;
            goto L51;
        }
        if (!(rate > 1.0f)) goto L51;
    }
    rate = 1.0f;
L51:;
    f32 smoothRate = al::calcSmoothRate(rate);
    sead::Vector3f* trans = al::getTransPtr(host->mPunpun);
    vector.setMul(targetPos, smoothRate);
    vector3 = vector;
    vector4.setMul(host->mStartTrans, 1.0f - smoothRate);
    vector2 = vector4;
    newTrans.setAdd(vector3, vector2);
    *trans = newTrans;
    host->updateSpin();
    if (host->mJumpStep >= jumpFrame) al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvAirWait);
}
