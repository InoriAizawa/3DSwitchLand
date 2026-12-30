#include "Boss/BunbunStateSpinAttackParts.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunSpinAttackParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/Bug.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttack.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackEnd.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackSign.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void BunbunStateSpinAttack::kill()
{
    al::setColliderFollowFloor(mBunbun, true);
    if (al::isAlive(mSpin) != 0) {
        al::LiveActor* spin = mSpin;
        spin->kill();
    }
    mIsDead = true;
}

void BunbunStateSpinAttack::appear()
{
    mIsDead = false;
    al::startMclAnim(mSpin, "Normal");
    al::setNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackSign);
}

void BunbunStateSpinAttackNrvAttack::execute(al::NerveKeeper* a1)
{
    ((BunbunStateSpinAttack*)a1->mHost)->exeAttack();
}

BunbunStateSpinAttack::BunbunStateSpinAttack(al::LiveActor* bunbun, al::LiveActorGroup* damageTracks, sead::Matrix34f* wallHitMtx, sead::Matrix34f* sideWallHitMtx, const char* paramSuffix)
{
    mBunbun = (Bunbun*)bunbun;
    mDamageTracks = damageTracks;
    mWallHitMtx = wallHitMtx;
    mSideWallHitMtx = sideWallHitMtx;
    mSpin = NULL;
    mParam = NULL;
    mSpin = al::getSubActor(bunbun, "Arm");
    void* param = operator new(0x14);
    if (param) {
        void* p2 = param;
        sead::FormatFixedSafeString<128> string("[\211\361\223\135\203\101\203\136\203\142\203\116]\215\125\214\202\216\236\212\324<%s>" /* [回転アタック]攻撃時間<%s> */, paramSuffix);
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(bunbun, string.cstr());
        field<s32>(p2, 0x4) = (s32)al::getActorParam(bunbun, "[\211\361\223\135\203\101\203\136\203\142\203\116]\227\134\222\233" /* [回転アタック]予兆 */);
        sead::FormatFixedSafeString<128> string2("[\211\361\223\135\203\101\203\136\203\142\203\116]\213\337\213\227\227\243<%s>" /* [回転アタック]近距離<%s> */, paramSuffix);
        field<s32>(p2, 0x8) = (s32)al::getActorParam(bunbun, string2.cstr());
        sead::FormatFixedSafeString<128> string3("[\211\361\223\135\203\101\203\136\203\142\203\116]\211\223\213\227\227\243<%s>" /* [回転アタック]遠距離<%s> */, paramSuffix);
        field<s32>(p2, 0xC) = (s32)al::getActorParam(bunbun, string3.cstr());
        param = p2;
        field<s32>(p2, 0x10) = (s32)al::getActorParam(bunbun, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    }
    mParam = (BunbunSpinAttackParam*)param;
    initNerve(&sBunbunStateSpinAttackNrvAttackEnd, 0);
}

void BunbunStateSpinAttackNrvAttackSign::execute(al::NerveKeeper* a1)
{
    BunbunStateSpinAttack* host = (BunbunStateSpinAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mBunbun, "AttackSign");
        al::invalidateHitSensors(host->mSpin);
    }
    al::ActorParamMove* signMove = host->mParam->mSignMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, signMove->mMoveAccel, signMove->mGravity, signMove->mMoveFriction, signMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateSpinAttackNrvAttackStart);
}

void BunbunStateSpinAttackNrvAttackStart::execute(al::NerveKeeper* a1)
{
    BunbunStateSpinAttack* host = (BunbunStateSpinAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mBunbun, "AttackStart");
        al::LiveActor* spin = host->mSpin;
        spin->makeActorAppeared();
        al::showShadow(host->mSpin);
        al::tryStartAction(host->mSpin, "SpinStart");
        al::validateHitSensors(host->mSpin);
        al::setColliderFollowFloor(host->mBunbun, false);
        if (host->mDamageTracks) al::startHitReaction(host->mBunbun, "\211\212\211\361\223\135\212\112\216\156" /* 炎回転開始 */);
    }
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateSpinAttackNrvAttack);
}
