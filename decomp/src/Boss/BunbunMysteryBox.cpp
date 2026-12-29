#include "Boss/BunbunMysteryBox.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvFireBallDown.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvPressDown.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvSpinAttack.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvTailDown.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvTired.hpp"
#include "Library/Nerve/BunbunMysteryBoxNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BunbunMysteryBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isSensorName(self, "WristL") && !al::isSensorName(self, "WristR") && !mStateSpinAttack->isSpinSensor(self)) {
        if (!al::isNerve(this, &sBunbunMysteryBoxNrvPressDown) && !al::isNerve(this, &sBunbunMysteryBoxNrvFireBallDown) && !al::isNerve(this, &sBunbunMysteryBoxNrvTailDown)) {
            if (!rp::isMsgPlayerTrample(msg, other, self) && !rp::isMsgTrample7Or10(msg)) {
                if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) {
                    al::startMclAnim(this, "ReactionFireBall");
                    mScaleState->startReaction();
                    al::startSeByNameWithParam(&((al::IUseAudioKeeper&)*this), "SeBmBunbunFireDamage", 0, (s16)mFireBallDamageNum);
                    if (al::isNerve(this, &sBunbunMysteryBoxNrvSpinAttack)) mStateSpinAttack->startReactionFireBall();
                    s32 damageNum = mFireBallDamageNum + 1;
                    mFireBallDamageNum = damageNum;
                    if (damageNum < 5) {
                        al::startHitReaction(this, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\137\203\201\201\133\203\127" /* ファイアボールダメージ */);
                        goto L2E;
                    }
                    mFireBallDamageNum = 0;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(this, "\203\164\203\100\203\103\203\101\203\173\201\133\203\213\203\211\203\130\203\147\203\137\203\201\201\133\203\127" /* ファイアボールラストダメージ */);
                    al::tryStartAction(this, "FireBallDown");
                    al::setNerve(this, &sBunbunMysteryBoxNrvFireBallDown);
                    return true;
                }
                isReceived = al::isMsgPlayerTailAttack(msg);
                if (isReceived) {
                    if (!al::isSensorName(self, "Head") && !al::isNerve(this, &sBunbunMysteryBoxNrvTired) && (!al::isNerve(this, &sBunbunMysteryBoxNrvSpinAttack) || !mStateSpinAttack->isAttackSignOrEnd())) return false;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReaction(this, "\202\265\202\301\202\333" /* しっぽ */);
                    al::tryStartAction(this, "TailDown");
                    al::setNerve(this, &sBunbunMysteryBoxNrvTailDown);
                    return true;
                }
            } else {
                if (!al::isNerve(this, &sBunbunMysteryBoxNrvTired)) {
                    isReceived = al::isSensorName(self, "Head");
                    if (!isReceived) return isReceived;
                }
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\223\245\202\335" /* 踏み */);
                al::tryStartAction(this, "PressDown");
                al::setNerve(this, &sBunbunMysteryBoxNrvPressDown);
                isReceived = true;
            }
        } else {
            if (al::isMsgPlayerFireBallAttack(msg)) goto L2E;
            isReceived = rp::isMsgTrample7Or10(msg);
            if (isReceived) goto L2E;
        }
        return isReceived;
    L2E:;
        rp::startHitReactionAttackerByMsg(msg, self, other);
        return true;
    }
    return false;
}

void BunbunMysteryBox::attackSensor(al::HitSensor* self, al::HitSensor* other)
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
        if (!al::isNerve(this, &sBunbunMysteryBoxNrvWait) && !al::isNerve(this, &sBunbunMysteryBoxNrvSpinAttack) && !al::isNerve(this, &sBunbunMysteryBoxNrvTired) && !al::isNerve(this, &sBunbunMysteryBoxNrvPressDown) && !al::isNerve(this, &sBunbunMysteryBoxNrvFireBallDown) && !al::isNerve(this, &sBunbunMysteryBoxNrvTailDown)) {
            toOther.setSub(other->mPosition, self->mPosition);
            f32 x37 = toOther.x;
            f32 y = toOther.y;
            f32 z = toOther.z;
            sead::Vector3f* gravity = &al::getGravity(this);
            if (!(x37 * gravity->x + y * gravity->y + z * gravity->z < 0.0f)) al::sendMsgEnemyAttack(other, self);
        }
    }
}

void BunbunMysteryBox::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Bunbun", NULL);
    copyMatrix(&mSpinWallHitMtxs[0], &sIdentityMatrix34);
    copyMatrix(&mSpinWallHitMtxs[1], &sIdentityMatrix34);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "SpinWallHit1", &mSpinWallHitMtxs[0]);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "SpinWallHit2", &mSpinWallHitMtxs[1]);
    mMoveParam = (BunbunMysteryBoxMoveParam*)al::getActorParam(this, "[\221\123\221\314]\222\342\216\176" /* [全体]停止 */);
    mWaitTime = al::getActorParamS32(this, "[\203\201\203\103\203\223]\221\322\213\100\216\236\212\324<MysteryBox>" /* [メイン]待機時間<MysteryBox> */);
    mTiredTime = al::getActorParamS32(this, "[\203\201\203\103\203\223]\224\346\202\352\216\236\212\324<MysteryBox>" /* [メイン]疲れ時間<MysteryBox> */);
    ItemStateScaleParam* scaleParam = new ItemStateScaleParam();
    mScaleParam = scaleParam;
    field<f32>(scaleParam, 0x10) = -0.15f;
    mScaleParam->mReactionSpring = 0.9f;
    mScaleParam->mReactionDamping = 0.7f;
    mScaleState = new ItemStateScale(mScaleParam);
    al::initNerve(this, &sBunbunMysteryBoxNrvWait, 1);
    BunbunStateSpinAttack* spinAttack = new BunbunStateSpinAttack(this, NULL, &mSpinWallHitMtxs[0], &mSpinWallHitMtxs[1], "MysteryBox");
    mStateSpinAttack = spinAttack;
    al::initNerveState(this, (al::NerveStateBase*)spinAttack, &sBunbunMysteryBoxNrvSpinAttack, "[\217\363\221\324]\203\130\203\163\203\223\203\101\203\136\203\142\203\116" /* [状態]スピンアタック */);
    al::startMclAnim(this, "Normal");
    makeActorAppeared();
}

BunbunMysteryBox::BunbunMysteryBox(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateSpinAttack = NULL;
    mFireBallDamageNum = 0;
    mMoveParam = NULL;
    mWaitTime = NULL;
    mTiredTime = NULL;
    mScaleState = NULL;
    mScaleParam = NULL;
}

void BunbunMysteryBoxNrvTailDown::execute(al::NerveKeeper* a1)
{
    ((BunbunMysteryBox*)a1->mHost)->exeDown();
}

void BunbunMysteryBox::control()
{
    mScaleState->update();
    al::setScale(this, mScaleState->mScale);
}

void BunbunMysteryBoxNrvWait::execute(al::NerveKeeper* a1)
{
    BunbunMysteryBox* host = (BunbunMysteryBox*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    BunbunMysteryBoxMoveParam* moveParam = host->mMoveParam;
    rp::walkAndTurnToPlayer(host, false, moveParam->mMoveAccel, moveParam->mGravity, moveParam->mMoveFriction, moveParam->mTurnSpeed);
    if (!al::isStep(host, *host->mWaitTime)) return;
    al::setNerve(host, &sBunbunMysteryBoxNrvSpinAttack);
}

void BunbunMysteryBoxNrvTired::execute(al::NerveKeeper* a1)
{
    BunbunMysteryBox* host = (BunbunMysteryBox*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Tired");
    BunbunMysteryBoxMoveParam* moveParam = host->mMoveParam;
    rp::walkAndTurnToPlayer(host, false, moveParam->mMoveAccel, moveParam->mGravity, moveParam->mMoveFriction, moveParam->mTurnSpeed);
    if (!al::isStep(host, *host->mTiredTime)) return;
    al::setNerve(host, &sBunbunMysteryBoxNrvWait);
}

void BunbunMysteryBoxNrvSpinAttack::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((BunbunMysteryBox*)a1->mHost, &sBunbunMysteryBoxNrvTired);
}

void BunbunMysteryBoxNrvPressDown::execute(al::NerveKeeper* a1)
{
    ((BunbunMysteryBox*)a1->mHost)->exeDown();
}

void BunbunMysteryBoxNrvFireBallDown::execute(al::NerveKeeper* a1)
{
    ((BunbunMysteryBox*)a1->mHost)->exeDown();
}
