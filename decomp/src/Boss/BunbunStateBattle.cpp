#include "Boss/BunbunStateBattle.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunBattleParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattleBase.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateBattleNrvDie.hpp"
#include "Library/Nerve/BunbunStateBattleNrvDiePressDown.hpp"
#include "Library/Nerve/BunbunStateBattleNrvFireBallDown.hpp"
#include "Library/Nerve/BunbunStateBattleNrvKouraAttack.hpp"
#include "Library/Nerve/BunbunStateBattleNrvPressDown.hpp"
#include "Library/Nerve/BunbunStateBattleNrvRecover.hpp"
#include "Library/Nerve/BunbunStateBattleNrvRecoverSign.hpp"
#include "Library/Nerve/BunbunStateBattleNrvSpinAttack.hpp"
#include "Library/Nerve/BunbunStateBattleNrvTailDown.hpp"
#include "Library/Nerve/BunbunStateBattleNrvTired.hpp"
#include "Library/Nerve/BunbunStateBattleNrvWait.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvRecoverShell.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackEnd.hpp"
#include "Library/Nerve/BunbunStateSpinAttackNrvAttackSign.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BunbunStateBattle::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v15;
    if (!al::isSensorName(self, "WristL") && !al::isSensorName(self, "WristR") && !mStateSpinAttack->isSpinSensor(self)) {
        if (al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvKouraAttack) && !mStateKouraAttack->isRecoverShell()) return mStateKouraAttack->receiveMsg(msg, other, self);
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvPressDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTailDown) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvKouraAttack) || mStateKouraAttack->isRecoverShell()) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDie) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDiePressDown)) {
            if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgTrample7Or10(msg)) {
                if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) {
                    mBunbun->startReactionFireBall();
                    al::IUseAudioKeeper* bunbun = (al::IUseAudioKeeper*)(void*)mBunbun;
                    s32 damageCount = (s16)mFireBallDamageCount;
                    if (bunbun) bunbun = (al::IUseAudioKeeper*)((u8*)bunbun + 0x8);
                    al::startSeByNameWithParam(bunbun, "SeBmBunbunFireDamage", 0, damageCount);
                    if (al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvSpinAttack)) mStateSpinAttack->startReactionFireBall();
                    s32 newDamageCount = mFireBallDamageCount + 1;
                    mFireBallDamageCount = newDamageCount;
                    if (newDamageCount < 5) {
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
                    if (!al::isSensorName(self, "Head") && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTired) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvSpinAttack) || !mStateSpinAttack->isAttackSignOrEnd())) return false;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(mBunbun, "\202\265\202\301\202\333" /* しっぽ */);
                    damage(msg);
                    return true;
                }
            } else {
                if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTired)) {
                    v15 = al::isSensorName(self, "Head");
                    if (!v15) return v15;
                }
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(mBunbun, "\223\245\202\335" /* 踏み */);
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

void BunbunStateBattle::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f toOther;
    if (mStateSpinAttack->isSpinSensor(self)) {
        mStateSpinAttack->attackSensor(self, other);
        return;
    }
    if (!al::isSensorPlayer(other)) {
        if (al::isSensorMapObj(other)) al::sendMsg53(other, self);
    } else {
        al::sendMsg43(other, self);
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvSpinAttack) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTired) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvRecoverSign) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvKouraAttack) || !mStateKouraAttack->isChangeShell()) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvPressDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvFireBallDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTailDown) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDie) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDiePressDown)) {
            toOther.setSub(other->mPosition, self->mPosition);
            f32 x57 = toOther.x;
            f32 y = toOther.y;
            f32 z = toOther.z;
            sead::Vector3f* gravity = &al::getGravity(mBunbun);
            if (!(x57 * gravity->x + y * gravity->y + z * gravity->z < 0.0f)) al::sendMsgEnemyAttack(other, self);
        }
    }
}

void BunbunStateBattle::control()
{
    sead::Vector3f playerPos;
    if (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvWait) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvRecoverSign) && !al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvRecover) && (!al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvSpinAttack) || !mStateSpinAttack->isAttackSign())) {
        mJointLookAtController->mIsValid = false;
        return;
    }
    playerPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&playerPos);
    mJointLookAtController->setTargetPos(playerPos);
}

BunbunStateBattle::BunbunStateBattle(Bunbun* bunbun, sead::Matrix34f* wallHitMtx1, sead::Matrix34f* wallHitMtx2, const char* roundName)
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
    void* param = operator new(16);
    if (param) {
        void* p2 = param;
        Bunbun* bunbun2 = mBunbun;
        sead::FormatFixedSafeString<128> string("[\203\201\203\103\203\223]\215\305\221\345\203\211\203\103\203\164<%s>" /* [メイン]最大ライフ<%s> */, roundName);
        field<s32>(p2, 0x0) = (s32)al::getActorParamS32(bunbun2, string.cstr());
        field<s32>(p2, 0x4) = (s32)al::getActorParamS32(bunbun2, "[\203\201\203\103\203\223]\221\322\213\100\216\236\212\324" /* [メイン]待機時間 */);
        sead::FormatFixedSafeString<128> string2("[\203\201\203\103\203\223]\224\346\202\352\216\236\212\324<1st>" /* [メイン]疲れ時間<1st> */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamS32(bunbun2, string2.cstr());
        param = p2;
        field<s32>(p2, 0xC) = (s32)al::getActorParam(bunbun2, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    }
    mParam = (BunbunBattleParam*)param;
    mLife = field<s32>(field<s32>(param, 0x0), 0x0);
    if (!mIsSecondRound) {
        initNerve(&sBunbunStateBattleNrvWait, 2);
    } else {
        initNerve(&sBunbunStateBattleNrvKouraAttack, 2);
    }
    mStateSpinAttack = new BunbunStateSpinAttack(mBunbun, NULL, wallHitMtx1, wallHitMtx2, roundName);
    mStateKouraAttack = new BunbunStateKouraAttack(mBunbun, NULL);
    al::initNerveState((al::IUseNerve*)this, mStateSpinAttack, &sBunbunStateBattleNrvSpinAttack, "[\217\363\221\324]\203\130\203\163\203\223\203\101\203\136\203\142\203\116" /* [状態]スピンアタック */);
    al::initNerveState((al::IUseNerve*)this, mStateKouraAttack, &sBunbunStateBattleNrvKouraAttack, "[\217\363\221\324]\203\122\203\105\203\211\203\101\203\136\203\142\203\116" /* [状態]コウラアタック */);
    al::startMclAnim(mBunbun, "Normal");
}

void al::BgmDirector::pauseMiniGameLine(s32 fadeFrames)
{
    mLineDirector->mMiniGameLine->pause(fadeFrames);
}

void BunbunStateBattleNrvTailDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattle*)a1->mHost)->exeDown();
}

sead::Vector3f* al::getSceneCameraPos()
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit2 = al::getLiveActorKit();
    return &liveActorKit2->mSceneCameraInfo->mLookAtCamera->mPos;
}

void rp::pauseMiniGameBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->pauseMiniGameLine(fadeFrames);
}

void BunbunStateSpinAttack::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorName(self, "SpinArm") || !al::isSensorPlayer(other)) {
        if (al::isSensorName(self, "Block") && al::isSensorMapObj(other) && isHitSpinSensor(self, other)) al::sendMsg53(other, self);
    } else if (isHitSpinSensor(self, other)) {
        al::sendMsg41(other, self);
        if (!al::isNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackEnd)) al::sendMsgEnemyAttack(other, self);
    }
}

bool BunbunStateSpinAttack::isAttackSignOrEnd()
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackSign)) {
        v2 = al::isNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackEnd);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

void BunbunStateSpinAttack::startReactionFireBall()
{
    al::startMclAnim(mSpin, "ReactionFireBall");
}

al::Se* al::startSeByNameWithParam(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 paramIndex, s32 value)
{
    al::Se* se = user->getAudioKeeper()->startSeByName(name, 0);
    al::setSeParam(se, paramIndex, value);
    return se;
}

// Takes one life and starts the nerve that fits the hit.
void BunbunStateBattle::damage(u32 msg)
{
    sead::Vector3f* velocity = al::getVelocityPtr(mBunbun);
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    mLife--;
    if (!mBunbun->mIsGenerated && mIsSecondRound && mLife <= 0) {
        if (mBunbun->getBgmType() == 0) {
            rp::stopBgm(5);
        } else {
            rp::pauseMiniGameBgm(5);
        }
    }
    if (al::isMsgPlayerTrample(msg) || rp::isMsgTrample7Or10(msg)) {
        al::tryStartAction(mBunbun, "PressDown");
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvPressDown);
        return;
    }
    if (mIsSecondRound && mLife <= 0) {
        al::tryStartAction(mBunbun, "Die");
        sead::Vector3f* cameraPos = al::getSceneCameraPos();
        al::faceToTarget(mBunbun, *cameraPos);
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDie);
        return;
    }
    if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) {
        al::tryStartAction(mBunbun, "FireBallDown");
        al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvFireBallDown);
        return;
    }
    if (!al::isMsgPlayerTailAttack(msg)) return;
    al::tryStartAction(mBunbun, "TailDown");
    al::setNerve((al::LiveActor*)this, &sBunbunStateBattleNrvTailDown);
}

bool BunbunStateKouraAttack::isRecoverShell()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateKouraAttackNrvRecoverShell);
}

// Whether a sensor belongs to the model of the spinning arms.
bool BunbunStateSpinAttack::isSpinSensor(al::HitSensor* sensor)
{
    return sensor->mParentActor == mSpin ? 1 : 0;
}

bool BunbunStateBattle::isLifeZero()
{
    return mLife <= 0 ? 1 : 0;
}

bool BunbunStateBattle::isDiePressDown()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvDiePressDown);
}

bool BunbunStateBattle::isKouraAttack()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateBattleNrvKouraAttack);
}

// The spin is a disk: the other sensor has to be at most 200 above the feet and within the arm's radius.
bool BunbunStateSpinAttack::isHitSpinSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f sensorToOther;
    sead::Vector3f vertical;
    sead::Vector3f horizontal;
    sead::Vector3f bodyToOther;
    f32 y;
    f32 z;
    s32 isHit;
    bodyToOther.setSub(other->mPosition, al::getTrans(mBunbun));
    vertical = bodyToOther;
    al::parallelizeVec(&vertical, al::getGravity(mBunbun), vertical);
    sead::Vector3f* vector3f = &al::getGravity(mBunbun);
    f32 x17 = vertical.x * -vector3f->x + vertical.y * -vector3f->y + vertical.z * -vector3f->z;
    if (!(x17 < 0.0f) && x17 <= 200.0f) {
        sensorToOther.setSub(other->mPosition, self->mPosition);
        horizontal = sensorToOther;
        al::verticalizeVec(&horizontal, al::getGravity(mBunbun), horizontal);
        f32 x30 = horizontal.x;
        y = horizontal.y;
        z = horizontal.z;
        if (__builtin_sqrtf(x30 * x30 + y * y + z * z) < self->mRadius + other->mRadius) {
            isHit = 1;
            return isHit;
        }
    }
    isHit = 0;
    return isHit;
}

bool BunbunStateSpinAttack::isAttackSign()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateSpinAttackNrvAttackSign);
}

void BunbunStateBattleNrvDie::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    BunbunStateSpinAttack* stateSpinAttack = host->mStateSpinAttack;
    if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    host->kill();
}

void BunbunStateBattleNrvWait::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Wait");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mWaitTime)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleNrvSpinAttack);
}

void BunbunStateBattleNrvTired::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Tired");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mTiredTime)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleNrvRecoverSign);
}

void BunbunStateBattleNrvRecover::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "Recover");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleNrvSpinAttack);
}

void BunbunStateBattleNrvDiePressDown::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    BunbunStateSpinAttack* stateSpinAttack = host->mStateSpinAttack;
    if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
    host->kill();
}

void BunbunStateBattleNrvSpinAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(BunbunStateBattle*)a1->mHost, &sBunbunStateBattleNrvTired);
}

void BunbunStateBattleNrvRecoverSign::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "RecoverSign");
    al::ActorParamMove* stopMove = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, stopMove->mMoveAccel, stopMove->mGravity, stopMove->mMoveFriction, stopMove->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleNrvRecover);
}

void BunbunStateBattleNrvKouraAttack::executeOnEnd(al::NerveKeeper* a1)
{
    (((BunbunStateBattle*)a1->mHost)->mBunbun)->endKouraAttack();
}

// The execute of the nerve sBunbunStateBattleNrvKouraAttack: the attack with the shell goes on until its state ends.
void BunbunStateBattleNrvKouraAttack::execute(al::NerveKeeper* a1)
{
    BunbunStateBattle* host = (BunbunStateBattle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mBunbun->startKouraAttackCamera();
    if (!al::updateNerveState((al::IUseNerve*)host)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateBattleNrvSpinAttack);
}

void BunbunStateBattleNrvPressDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattle*)a1->mHost)->exeDown();
}

void BunbunStateBattleNrvFireBallDown::execute(al::NerveKeeper* a1)
{
    ((BunbunStateBattle*)a1->mHost)->exeDown();
}
