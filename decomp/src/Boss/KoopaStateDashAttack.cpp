#include "Boss/KoopaStateDashAttack.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KoopaStateDashAttackNrvAttack.hpp"
#include "Library/Nerve/KoopaStateDashAttackNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void KoopaStateDashAttack::kill()
{
    mIsDead = true;
}

void KoopaStateDashAttack::appear()
{
    s32 b58[18];
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateDashAttackNrvAttack);
    sead::Vector3f* koopaTrans = &al::getTrans(mKoopa);
    f32 x5 = koopaTrans->x;
    f32 y = koopaTrans->y;
    mStartTrans.z = koopaTrans->z;
    mStartTrans.x = x5;
    mStartTrans.y = y;
    sead::Vector3f* vector3f2 = &al::getTrans(mKoopa);
    s32 x6 = bits(vector3f2->x);
    s32 y2 = bits(vector3f2->y);
    field<s32>(b58, 0x20) = bits(vector3f2->z);
    field<s32>(b58, 0x18) = x6;
    field<s32>(b58, 0x1C) = y2;
    sead::Vector3f* switchTrans = &rp::getKoopaLastSwitchTrans(mKoopa);
    s32 x7 = bits(switchTrans->x);
    s32 y3 = bits(switchTrans->y);
    field<s32>(b58, 0x2C) = bits(switchTrans->z);
    field<s32>(b58, 0x24) = x7;
    field<s32>(b58, 0x28) = y3;
    ((sead::Vector3f*)((s32)b58 + 0x30))->setSub(*(sead::Vector3f*)((s32)b58 + 0x24), *(sead::Vector3f*)((s32)b58 + 0x18));
    copy<3>((void*)((s32)b58 + 0xC), (void*)((s32)b58 + 0x30));
    al::normalize((sead::Vector3f*)((s32)b58 + 0x3C), *(sead::Vector3f*)((s32)b58 + 0xC));
    ((sead::Vector3f*)((s32)b58 + 0x30))->setSub(rp::getPlayerPos(), *(sead::Vector3f*)((s32)b58 + 0x18));
    copy<3>((void*)((s32)b58 + 0xC), (void*)((s32)b58 + 0x30));
    al::normalize((sead::Vector3f*)b58, *(sead::Vector3f*)((s32)b58 + 0xC));
    crossProduct((sead::Vector3f*)((s32)b58 + 0x30), (sead::Vector3f*)((s32)b58 + 0x3C), &sead::Vector3f::ey);
    if (field<f32>(b58, 0x30) * field<f32>(b58, 0x0) + field<f32>(b58, 0x34) * field<f32>(b58, 0x4) + field<f32>(b58, 0x38) * field<f32>(b58, 0x8) < 0.0f) {
        mIsReverse = true;
    } else {
        mIsReverse = false;
    }
}

void KoopaStateDashAttackNrvAttack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f targetPos;
    sead::Vector3f vector2;
    sead::Vector3f playerTrans;
    sead::Vector3f dirToPlayer;
    sead::Vector3f vector;
    KoopaStateDashAttack* host = (KoopaStateDashAttack*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) al::tryStartAction(host->mKoopa, host->mIsReverse ? "DashAttackReverse" : "DashAttack");
    bool v5 = al::isLessEqualStep((al::IUseNerve*)host, 0x17);
    if (v5) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        f32 x13 = vector3f->x;
        f32 y = vector3f->y;
        playerTrans.z = vector3f->z;
        playerTrans.x = x13;
        playerTrans.y = y;
        sead::Vector3f* vector3f2 = &rp::getPlayerPos();
        rp::calcDashPathPos(&targetPos, host->mKoopa, *vector3f2);
        vector.setSub(playerTrans, al::getTrans(host->mKoopa));
        vector2 = vector;
        al::normalize(&dirToPlayer, vector2);
        vector4.setMul(dirToPlayer, 400.0f);
        vector3 = vector4;
        targetPos.setSub(targetPos, vector3);
        rp::calcDashPathPos(&targetPos, host->mKoopa, targetPos);
        f32 x40 = al::calcNerveRate((al::IUseNerve*)host, 0x17);
        al::lerpVec(al::getTransPtr(host->mKoopa), host->mStartTrans, targetPos, x40);
        bool v14 = al::isGreaterEqualStep((al::IUseNerve*)host, 8);
        if (v14) {
            sead::Vector3f* turnTarget = &rp::getPlayerPos();
            rp::turnToTargetDegree(host->mKoopa, *turnTarget, 6.0f);
        }
    }
    bool v18 = al::isActionEnd(host->mKoopa);
    if (!v18) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateDashAttackNrvEnd);
}

KoopaStateDashAttack::KoopaStateDashAttack(Koopa* koopa)
{
    mKoopa = koopa;
    mStartTrans = *&sead::Vector3f::zero;
    mIsReverse = false;
    initNerve(&sKoopaStateDashAttackNrvAttack, 0);
}

sead::Vector3f& rp::getKoopaLastSwitchTrans(Koopa* koopa)
{
    return al::getTrans(koopa->mParts->mLastSwitch);
}

void KoopaStateDashAttackNrvEnd::execute(al::NerveKeeper* a1)
{
    KoopaStateDashAttack* host = (KoopaStateDashAttack*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) al::tryStartAction(host->mKoopa, host->mIsReverse ? "DashAttackEndReverse" : "DashAttackEnd");
    bool v5 = al::isActionEnd(host->mKoopa);
    if (!v5) return;
    host->kill();
}
