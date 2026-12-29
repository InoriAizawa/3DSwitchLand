#include "Boss/BunbunStateBattleVs2Parts.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunBattleParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateBattleBase.hpp"
#include "Boss/BunbunStateBattleVs2.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvDie.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvDiePressDown.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvFireBallDown.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvKouraAttack.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvPressDown.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvRecover.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvRecoverSign.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvSpinAttack.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvTailDown.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvTired.hpp"
#include "Library/Nerve/BunbunStateBattleVs2NrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BunbunStateBattleVs2::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v15;
    if (!al::isSensorName(self, "WristL") && !al::isSensorName(self, "WristR") && !mStateSpinAttack->isSpinSensor(self)) {
        if (al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvKouraAttack) && !mStateKouraAttack->isRecoverShell()) return mStateKouraAttack->receiveMsg(msg, other, self);
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvPressDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTailDown) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvKouraAttack) || mStateKouraAttack->isRecoverShell()) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDie) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDiePressDown)) {
            if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgTrample7Or10(msg)) {
                if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) {
                    mBunbun->startReactionFireBall();
                    al::IUseAudioKeeper* bunbun = (al::IUseAudioKeeper*)(void*)mBunbun;
                    s32 v28 = (s16)mFireBallDamageCount;
                    if (bunbun) bunbun = (al::IUseAudioKeeper*)((u8*)bunbun + 0x8);
                    al::startSeByNameWithParam(bunbun, "SeBmBunbunFireDamage", 0, v28);
                    if (al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvSpinAttack)) mStateSpinAttack->startReactionFireBall();
                    s32 v33 = mFireBallDamageCount + 1;
                    mFireBallDamageCount = v33;
                    if (v33 < 5) {
                        al::startHitReaction(mBunbun, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\137\203\201\201\133\203\127" /* ファイアボールダメージ */);
                        goto L67;
                    }
                    mFireBallDamageCount = 0;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(mBunbun, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\211\203\130\203\147\203\137\203\201\201\133\203\127" /* ファイアボールラストダメージ */);
                    damage(msg);
                    return true;
                }
                v15 = al::isMsgPlayerTailAttack(msg);
                if (v15) {
                    if (!al::isSensorName(self, "Head") && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTired) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvSpinAttack) || !mStateSpinAttack->isAttackSignOrEnd())) return false;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(mBunbun, "\202\265\202\301\202\333" /* しっぽ */);
                    damage(msg);
                    return true;
                }
            } else {
                if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTired)) {
                    v15 = al::isSensorName(self, "Head");
                    if (!v15) return v15;
                }
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(mBunbun, "\223\245\202\335" /* 踏み */);
                al::tryStartAction(mBunbun, "PressDown");
                damage(msg);
                v15 = true;
            }
        } else {
            if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) goto L67;
            v15 = rp::isMsgTrample7Or10(msg);
            if (v15) goto L67;
        }
        return v15;
    L67:;
        rp::startHitReactionAttackerByMsg(msg, self, other);
        return true;
    }
    return false;
}

void BunbunStateBattleVs2::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f otherDir;
    if (mStateSpinAttack->isSpinSensor(self)) {
        mStateSpinAttack->attackSensor(self, other);
        return;
    }
    if (!al::isSensorPlayer(other)) {
        if (al::isSensorMapObj(other)) al::sendMsg53(other, self);
    } else {
        al::sendMsg43(other, self);
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvSpinAttack) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTired) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvRecoverSign) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvKouraAttack) || !mStateKouraAttack->isChangeShell()) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvPressDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTailDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDie) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDiePressDown)) {
            otherDir.setSub(other->mPosition, self->mPosition);
            f32 otherDirX = otherDir.x;
            f32 otherDirY = otherDir.y;
            f32 otherDirZ = otherDir.z;
            sead::Vector3f* gravity = &al::getGravity(mBunbun);
            if (!(otherDirX * gravity->x + otherDirY * gravity->y + otherDirZ * gravity->z < 0.0f)) al::sendMsgEnemyAttack(other, self);
        }
    }
}

void BunbunStateBattleVs2::control()
{
    sead::Vector3f vector2;
    if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvRecoverSign) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvRecover) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvSpinAttack) || !mStateSpinAttack->isAttackSign())) {
        mJointLookAtController->mIsValid = false;
        return;
    }
    vector2 = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&vector2);
    mJointLookAtController->setTargetPos(vector2);
}

BunbunStateBattleVs2::BunbunStateBattleVs2(Bunbun* bunbun, al::LiveActorGroup* shellTracks, sead::Matrix34f* wallHitMtx1, sead::Matrix34f* wallHitMtx2, const char* roundName)
    : BunbunStateBattleBase("\203\165\203\223\203\165\203\223\220\355\223\254" /* ブンブン戦闘 */, bunbun)
{
    sead::Vector2f vector2;
    sead::Vector2f vector;
    mLife = 0;
    mFireBallDamageCount = 0;
    mStateSpinAttack = NULL;
    mStateKouraAttack = NULL;
    mParam = NULL;
    mIsSecondRound = al::isEqualString(roundName, "2nd");
    mJointLookAtController = NULL;
    mShellTracks = shellTracks;
    mJointLookAtController = al::initJointLookAtController(mBunbun, 2);
    vector2.x = -10.0f;
    vector2.y = 30.0f;
    vector.x = 0.0f;
    vector.y = 15.0f;
    al::appendJointLookAt(mJointLookAtController, mBunbun, "EyeL", &vector2, 1.0f, &vector, &sead::Vector3f::ex, &sead::Vector3f::ey, "Head", &sead::Vector3f::ez, &sead::Vector3f::ex);
    vector.x = -30.0f;
    vector.y = 10.0f;
    vector2.x = 0.0f;
    vector2.y = 15.0f;
    al::appendJointLookAt(mJointLookAtController, mBunbun, "EyeR", &vector, 1.0f, &vector2, &sead::Vector3f::ex, &sead::Vector3f::ey, "Head", &sead::Vector3f::ez, &sead::Vector3f::ex);
    mJointLookAtController->mIsKeepQuatOutOfView = true;
    void* p = operator new(16);
    if (p) {
        void* p2 = p;
        Bunbun* bunbun2 = mBunbun;
        sead::FormatFixedSafeString<128> string("[\203\201\203\103\203\223]\215\305\221\345\203\211\203\103\203\164<%s>" /* [メイン]最大ライフ<%s> */, roundName);
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(bunbun2, string.cstr());
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(bunbun2, "[\203\201\203\103\203\223]\221\322\213\100\216\236\212\324" /* [メイン]待機時間 */);
        sead::FormatFixedSafeString<128> string2("[\203\201\203\103\203\223]\224\346\202\352\216\236\212\324<%s>" /* [メイン]疲れ時間<%s> */, roundName);
        field<s32>(p2, 0x8) = (s32)al::getActorParamS32(bunbun2, string2.cstr());
        p = p2;
        field<s32>(p2, 0xC) = (s32)al::getActorParam(bunbun2, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    }
    mParam = (BunbunBattleParam*)p;
    mLife = field<s32>(field<s32>(p, 0x0), 0x0);
    if (!mIsSecondRound) {
        initNerve(&sBunbunStateBattleVs2NrvWait, 2);
    } else {
        initNerve(&sBunbunStateBattleVs2NrvKouraAttack, 2);
    }
    mStateSpinAttack = new BunbunStateSpinAttack(mBunbun, mShellTracks, wallHitMtx1, wallHitMtx2, roundName);
    mStateKouraAttack = new BunbunStateKouraAttack(mBunbun, mShellTracks);
    al::initNerveState((al::IUseNerve*)this, mStateSpinAttack, &sBunbunStateBattleVs2NrvSpinAttack, "[\217\363\221\324]\203\130\203\163\203\223\203\101\203\136\203\142\203\116" /* [状態]スピンアタック */);
    al::initNerveState((al::IUseNerve*)this, mStateKouraAttack, &sBunbunStateBattleVs2NrvKouraAttack, "[\217\363\221\324]\203\122\203\105\203\211\203\101\203\136\203\142\203\116" /* [状態]コウラアタック */);
    al::startMclAnim(mBunbun, "Normal");
}

void BunbunStateBattleVs2NrvTailDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattleVs2*)a1->mHost)->exeDown();
}

void BunbunStateBattleVs2::damage(u32 msg)
{
    sead::Vector3f* velocity = al::getVelocityPtr(mBunbun);
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    mLife--;
    for (s32 i = 0; mShellTracks->mActorNum > i; i++) {
        al::LiveActor* shellTrack = mShellTracks->mActors[i];
        shellTrack->kill();
    }
    if (!mBunbun->mIsGenerated && mIsSecondRound && mLife <= 0) {
        if (mBunbun->getBgmType() == 0) {
            rp::stopBgm(5);
        } else {
            rp::pauseMiniGameBgm(5);
        }
    }
    if (al::isMsgPlayerTrample(msg) || rp::isMsgTrample7Or10(msg)) {
        al::tryStartAction(mBunbun, "PressDown");
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvPressDown);
        return;
    }
    if (mIsSecondRound && mLife <= 0) {
        al::tryStartAction(mBunbun, "Die");
        sead::Vector3f* cameraPos = al::getSceneCameraPos();
        al::faceToTarget(mBunbun, *cameraPos);
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDie);
        return;
    }
    if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) {
        al::tryStartAction(mBunbun, "FireBallDown");
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvFireBallDown);
        return;
    }
    if (!al::isMsgPlayerTailAttack(msg)) return;
    al::tryStartAction(mBunbun, "TailDown");
    al::setNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvTailDown);
}

bool BunbunStateBattleVs2::isLifeZero()
{
    return mLife <= 0 ? 1 : 0;
}

bool BunbunStateBattleVs2::isDiePressDown()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvDiePressDown);
}

bool BunbunStateBattleVs2::isKouraAttack()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateBattleVs2NrvKouraAttack);
}

void BunbunStateBattleVs2NrvDie::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        BunbunStateSpinAttack* stateSpinAttack = host->mStateSpinAttack;
        if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    }
    host->kill();
}

void BunbunStateBattleVs2NrvWait::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Wait");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mWaitTime)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleVs2NrvSpinAttack);
}

void BunbunStateBattleVs2NrvTired::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Tired");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mTiredTime)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleVs2NrvRecoverSign);
}

void BunbunStateBattleVs2NrvRecover::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Recover");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleVs2NrvSpinAttack);
}

void BunbunStateBattleVs2NrvDiePressDown::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        BunbunStateSpinAttack* stateSpinAttack = host->mStateSpinAttack;
        if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    }
    host->kill();
}

void BunbunStateBattleVs2NrvSpinAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(BunbunStateBattleVs2*)a1->mHost, &sBunbunStateBattleVs2NrvTired);
}

void BunbunStateBattleVs2NrvRecoverSign::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "RecoverSign");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleVs2NrvRecover);
}

void BunbunStateBattleVs2NrvKouraAttack::executeOnEnd(al::NerveKeeper* a1)
{
    (((BunbunStateBattleVs2*)a1->mHost)->mBunbun)->endKouraAttack();
}

// The execute of the nerve sBunbunStateBattleVs2NrvKouraAttack: the attack with the shell goes on until its state ends.
void BunbunStateBattleVs2NrvKouraAttack::execute(al::NerveKeeper* a1)
{
    BunbunStateBattleVs2* host = (BunbunStateBattleVs2*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mBunbun->startKouraAttackCamera();
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleVs2NrvSpinAttack);
}

void BunbunStateBattleVs2NrvPressDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattleVs2*)a1->mHost)->exeDown();
}

void BunbunStateBattleVs2NrvFireBallDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattleVs2*)a1->mHost)->exeDown();
}
