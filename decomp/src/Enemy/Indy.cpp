#include "Enemy/Indy.hpp"

#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCountUpCoinThree.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/IndyNrvAttackSuccess.hpp"
#include "Library/Nerve/IndyNrvBlowDown.hpp"
#include "Library/Nerve/IndyNrvPanic.hpp"
#include "Library/Nerve/IndyNrvPanicEnd.hpp"
#include "Library/Nerve/IndyNrvPanicStart.hpp"
#include "Library/Nerve/IndyNrvPanicStartReaction.hpp"
#include "Library/Nerve/IndyNrvPanicTurn.hpp"
#include "Library/Nerve/IndyNrvPressDown.hpp"
#include "Library/Nerve/IndyNrvTurn.hpp"
#include "Library/Nerve/IndyNrvWait.hpp"
#include "Library/Nerve/IndyNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Indy::turnToRailDir()
{
    sead::Vector3f railDir;
    f32 z;
    al::RailRider* railRider = mRailKeeper->mRailRider;
    if (!railRider->mIsGoingToEnd) {
        f32 x = -railRider->mDirection.y;
        f32 x2 = -railRider->mDirection.z;
        railDir.x = -railRider->mDirection.x;
        railDir.y = x;
        railDir.z = x2;
    } else {
        z = railRider->mDirection.z;
        copy<2>(&railDir, &railRider->mDirection);
        railDir.z = z;
    }
    al::turnQuatToDirection(this, railDir, 180.0f);
}

bool rp::tryReceiveMsgBlowDown(u32 msg, al::HitSensor* other, al::HitSensor* self, EnemyStateBlowDown* state)
{
    bool isReceived;
    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgGororiAttack(msg) && !al::isMsgGororiBigAttack(msg)) {
        isReceived = al::isMsg50(msg);
        if (!isReceived) return isReceived;
    }
    al::onCollide(state->mActor);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    rp::startHitReactionBlowHitByMsg(msg, state->mActor, other, self);
    state->setBlowDirFromSensor(other);
    isReceived = true;
    state->mMsg = msg;
    return isReceived;
}

bool rp::tryAppearCountUpCoinThreeAtStep7(al::LiveActor* actor)
{
    bool isAppearStep = al::isStep(actor, 7);
    if (isAppearStep) {
        rp::appearCountUpCoinThreeAbove(actor, al::getTrans(actor));
        isAppearStep = true;
    }
    return isAppearStep;
}

bool Indy::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool result;
    if (!al::isNerve(this, &sIndyNrvPressDown) && !al::isNerve(this, &sIndyNrvBlowDown) && (!al::isNerve(this, &sIndyNrvPanicStart) || !al::isLessStep(this, 0xA)) && (!al::isNerve(this, &sIndyNrvPanicStartReaction) || !al::isLessStep(this, 0xA))) {
        result = al::isSensorName(self, "Body");
        if (result) {
            if ((al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg) || al::isMsgPlayerTailAttack(msg)) && !al::isNerve(this, &sIndyNrvPanic) && !al::isNerve(this, &sIndyNrvPanicTurn) && !al::isNerve(this, &sIndyNrvPanicStart) && !al::isNerve(this, &sIndyNrvPanicStartReaction)) {
                if (al::isMsgPlayerBoomerangReflect(msg)) al::startHitReaction(this, "\203\165\201\133\203\201\203\211\203\223\202\120\224\255\226\332" /* ブーメラン１発目 */);
                turnToRailDir();
                al::setNerve(this, &sIndyNrvPanicStartReaction);
                return true;
            }
            if (rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState)) {
                if (al::isNerve(this, &sIndyNrvPanic) || al::isNerve(this, &sIndyNrvPanicTurn) || al::isNerve(this, &sIndyNrvPanicStart) || al::isNerve(this, &sIndyNrvPanicStartReaction)) mBlowDownState->mActionName = "PanicBlowDown";
                al::setNerve(this, &sIndyNrvBlowDown);
                return true;
            }
            if (!rp::isMsgPlayerTrample(msg, other, self)) {
                result = rp::isMsgPlayerHipDropAll(msg);
                if (!result) return result;
                rp::startHitReactionAttackerByMsg(msg, self, other);
            } else {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                if (!al::isNerve(this, &sIndyNrvPanic) && !al::isNerve(this, &sIndyNrvPanicTurn) && !al::isNerve(this, &sIndyNrvPanicStart) && !al::isNerve(this, &sIndyNrvPanicStartReaction)) {
                    turnToRailDir();
                    al::setNerve(this, &sIndyNrvPanicStart);
                    return true;
                }
            }
            al::setNerve(this, &sIndyNrvPressDown);
            return true;
        }
    } else {
        result = false;
    }
    return result;
}

void Indy::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorPlayer(other) && al::isSensorName(self, "Attack") && !al::isNerve(this, &sIndyNrvPressDown)) {
        al::sendMsg41(other, self);
        if (!al::isNerve(this, &sIndyNrvBlowDown) && !al::isNerve(this, &sIndyNrvAttackSuccess) && rp::sendMsgEnemyAttackUnlessTrampled(other, self)) {
            if (al::isNerve(this, &sIndyNrvPanic) || al::isNerve(this, &sIndyNrvPanicTurn) || al::isNerve(this, &sIndyNrvPanicStart) || al::isNerve(this, &sIndyNrvPanicStartReaction)) al::tryStartAction(this, "PanicEnd");
            al::setNerve(this, &sIndyNrvAttackSuccess);
        }
    }
}

void Indy::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::setSyncRailToNearestPos(this);
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    rp::initItemCoin(this, info, 3);
    rp::initItemKinokoSuper(this, info);
    al::offCollide(this);
    al::initNerve(this, &sIndyNrvWalk, 1);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sIndyNrvBlowDown, "[State] \220\201\202\301\224\362\202\321\216\200" /* [State] 吹っ飛び死 */);
    makeActorAppeared();
}

void Indy::kill()
{
    al::startHitReactionDeath(this);
    EnemyCounter* enemyCounter = mEnemyCounter;
    if (enemyCounter && enemyCounter->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(this);
        rp::appearItemKinokoSuper(this, al::getTrans(this), *quat);
        al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    al::LiveActor::kill();
}

void Indy::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

Indy::Indy(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBlowDownState = NULL;
    mEnemyCounter = NULL;
    mClippingCenter.x = 0.0f;
    mClippingCenter.y = 0.0f;
    mClippingCenter.z = 0.0f;
    mPanicStep = 0;
}

void IndyNrvWalk::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Walk");
        host->turnToRailDir();
    }
    al::moveSyncRail(host, 6.0f);
    al::turnToRailDir(host, 10.0f);
    if (!al::isRailReachedEdge(host)) return;
    al::setNerve(host, &sIndyNrvWait);
}

void IndyNrvTurn::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Turn");
        al::reverseRail(host);
    }
    if (!al::turnToRailDir(host, 10.0f)) return;
    al::setNerve(host, &sIndyNrvWalk);
}

void IndyNrvPanic::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Panic");
    al::moveSyncRail(host, 13.0f);
    al::turnToRailDir(host, 20.0f);
    if (al::isRailReachedEdge(host)) {
        al::setNerve(host, &sIndyNrvPanicTurn);
        return;
    }
    s32 panicStep = host->mPanicStep;
    if (panicStep < 0xF0) {
        host->mPanicStep = panicStep + 1;
        return;
    }
    al::setNerve(host, &sIndyNrvPanicEnd);
}

void IndyNrvWait::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isStep(host, 0x2D)) return;
    al::setNerve(host, &sIndyNrvTurn);
}

void IndyNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) rp::appearCountUpCoinThreeByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void IndyNrvPanicEnd::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PanicEnd");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sIndyNrvWalk);
}

void IndyNrvPanicTurn::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::reverseRail(host);
    if (!al::turnToRailDir(host, 20.0f)) {
        host->mPanicStep++;
        return;
    }
    al::setNerve(host, &sIndyNrvPanic);
}

void IndyNrvPressDown::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) rp::tryAppearCountUpCoinThreeAtStep7(host);
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void IndyNrvPanicStart::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isNerve(host, &sIndyNrvPanicStartReaction)) {
            al::tryStartAction(host, "PanicStart");
        } else {
            al::tryStartAction(host, "PanicStartReaction");
        }
        host->mPanicStep = 0;
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sIndyNrvPanic);
}

void IndyNrvAttackSuccess::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSuccess");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sIndyNrvWalk);
}

void IndyNrvPanicStartReaction::execute(al::NerveKeeper* a1)
{
    Indy* host = (Indy*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (!al::isNerve(host, &sIndyNrvPanicStartReaction)) {
            al::tryStartAction(host, "PanicStart");
        } else {
            al::tryStartAction(host, "PanicStartReaction");
        }
        host->mPanicStep = 0;
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sIndyNrvPanic);
}
