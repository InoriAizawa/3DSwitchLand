#include "Boss/KoopaStateJumpHorizontal.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaMoveTrans.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateJumpHorizontalNrvJump.hpp"
#include "Library/Nerve/KoopaStateJumpHorizontalNrvLand.hpp"
#include "Library/Nerve/KoopaStateJumpHorizontalNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void KoopaStateJumpHorizontal::decideTarget()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f offset;
    sead::Vector3f jumpTarget2;
    sead::Vector3f vector3;
    sead::Vector3f frontDir;
    sead::Vector3f vector2;
    sead::Vector3f switchDir;
    sead::Vector3f switchOffset;
    sead::Vector3f playerDir;
    sead::Vector3f toPlayer;
    sead::Vector3f jumpTarget;
    sead::Vector3f vector;
    s32 jumpStep;
    s32 areaOfPlayer = mKoopa->getPlayerAreaId();
    s32 areaOfKoopa = mKoopa->getMovePointAreaId();
    rp::calcDirToKoopaSwitch(&switchDir, mKoopa);
    sead::Vector3f* vector3f2 = &rp::getPlayerPos();
    f32 x5 = vector3f2->x;
    f32 y = vector3f2->y;
    mPlayerTrans.z = vector3f2->z;
    mPlayerTrans.x = x5;
    mPlayerTrans.y = y;
    if (areaOfPlayer != areaOfKoopa) {
        mIsJumpBack = true;
        mJumpHeight = 800.0f;
        mJumpStep = 0x1E;
        vector.setMul(switchDir, 1000.0f);
        switchOffset = vector;
        vector3.setAdd(mPlayerTrans, switchOffset);
        jumpTarget = vector3;
        mKoopa->selectMovePointNormal(jumpTarget, areaOfPlayer);
    } else {
        mJumpHeight = 500.0f;
        vector5.setMul(switchDir, 500.0f);
        offset = vector5;
        vector6.setAdd(mPlayerTrans, offset);
        jumpTarget2 = vector6;
        mKoopa->selectMovePointOther(jumpTarget2, areaOfPlayer);
        sead::Vector3f* moveEnd = &mKoopa->getMoveEndTrans();
        vector2.setSub(*moveEnd, mKoopa->getMoveStartTrans());
        f32 moveX = vector2.x;
        f32 moveY = vector2.y;
        f32 moveZ = vector2.z;
        offset.x = moveX;
        offset.y = moveY;
        offset.z = moveZ;
        if (!(switchDir.x * moveX + switchDir.y * moveY + switchDir.z * moveZ > 0.0f)) {
            jumpStep = 0x2D;
            mIsJumpBack = false;
        } else {
            mIsJumpBack = true;
            jumpStep = 0x23;
        }
        mJumpStep = jumpStep;
    }
    vector4.setSub(mPlayerTrans, mKoopa->getMoveEndTrans());
    toPlayer = vector4;
    al::tryNormalize(&playerDir, toPlayer);
    al::calcFrontDir(&frontDir, mKoopa);
    f32 dot = playerDir.x * frontDir.x + playerDir.y * frontDir.y + playerDir.z * frontDir.z;
    if (dot < -1.0f) {
        dot = -1.0f;
    } else if (dot > 1.0f) {
        dot = 1.0f;
    }
    f32 angle = acosF(dot);
    mTurnDegree = angle * 57.295776f / (f32)mJumpStep;
}

void KoopaStateJumpHorizontal::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateJumpHorizontalNrvStart);
}

KoopaStateJumpHorizontal::KoopaStateJumpHorizontal(Koopa* koopa)
{
    mKoopa = koopa;
    mJumpStep = 0;
    mJumpHeight = 0.0f;
    f32 playerY = sead::Vector3f::zero.y;
    f32 playerZ = sead::Vector3f::zero.z;
    mPlayerTrans.x = sead::Vector3f::zero.x;
    mPlayerTrans.y = playerY;
    mPlayerTrans.z = playerZ;
    mTurnDegree = 0.0f;
    mIsJumpBack = false;
    initNerve(&sKoopaStateJumpHorizontalNrvStart, 0);
}

void KoopaStateJumpHorizontalNrvJump::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpHorizontal* host = (KoopaStateJumpHorizontal*)a1->mHost;
    f32 rate = al::calcNerveRate((al::IUseNerve*)host, host->mJumpStep);
    Koopa* koopa = host->mKoopa;
    f32 x5 = rate;
    sead::Vector3f* trans = al::getTransPtr(koopa);
    rp::calcKoopaMoveTrans(trans, koopa, x5, host->mJumpHeight);
    host->mKoopa->turnToTargetFromMovePoint(host->mPlayerTrans, host->mTurnDegree);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, host->mJumpStep)) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpHorizontalNrvLand);
}

void KoopaStateJumpHorizontalNrvLand::execute(al::NerveKeeper* a1)
{
    KoopaStateJumpHorizontal* host = (KoopaStateJumpHorizontal*)a1->mHost;
    bool isFirst = al::isFirstStep((al::IUseNerve*)host);
    if (isFirst) {
        al::tryStartAction(host->mKoopa, host->mIsJumpBack ? "JumpBackLand" : "Land");
        al::startHitReaction(host->mKoopa, "\222\205\222\156" /* 着地 */);
    }
    bool isAnimEnd = al::isActionEnd(host->mKoopa);
    if (!isAnimEnd) return;
    host->kill();
}

void KoopaStateJumpHorizontalNrvStart::execute(al::NerveKeeper* a1)
{
    Koopa* koopa;
    const char* actionName;
    KoopaStateJumpHorizontal* host = (KoopaStateJumpHorizontal*)a1->mHost;
    bool isFirst = al::isFirstStep((al::IUseNerve*)host);
    if (isFirst) {
        host->decideTarget();
        bool isTailAttack = al::isActionPlaying(host->mKoopa, "TailAttack");
        bool isJumpBack = host->mIsJumpBack;
        if (!isTailAttack) {
            koopa = host->mKoopa;
            actionName = isJumpBack ? "JumpBackNormal" : "JumpNormal";
        } else {
            koopa = host->mKoopa;
            actionName = isJumpBack ? "JumpBackCancel" : "JumpCancel";
        }
        al::tryStartAction(koopa, actionName);
    }
    bool v9 = al::isGreaterEqualStep((al::IUseNerve*)host, host->mIsJumpBack ? 0xA : 0x1E);
    if (!v9) return;
    al::setNerve((al::LiveActor*)host, &sKoopaStateJumpHorizontalNrvJump);
}
