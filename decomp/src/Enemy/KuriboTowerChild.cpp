#include "Enemy/KuriboTowerStack.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/KuriboTowerChildFollow.hpp"
#include "Enemy/KuriboTowerReflect.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/WalkerStateAttack.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/KuriboTowerChildNrvAttack.hpp"
#include "Library/Nerve/KuriboTowerChildNrvBlowDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvChase.hpp"
#include "Library/Nerve/KuriboTowerChildNrvFall.hpp"
#include "Library/Nerve/KuriboTowerChildNrvFindPlayer.hpp"
#include "Library/Nerve/KuriboTowerChildNrvHipDropPressDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvLand.hpp"
#include "Library/Nerve/KuriboTowerChildNrvPressDown.hpp"
#include "Library/Nerve/KuriboTowerChildNrvStacked.hpp"
#include "Library/Nerve/KuriboTowerChildNrvSurprise.hpp"
#include "Library/Nerve/KuriboTowerChildNrvWalkRail.hpp"
#include "Library/Nerve/KuriboTowerChildNrvWander.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void KuriboTower::startAttackAll()
{
    s32 i = 0;
    for (;;) {
        KuriboTowerStack* stack = mStack;
        if (stack->mTopIndex + 1 <= i) break;
        stack->mChildren[i]->startAttack();
        i++;
    }
}

void KuriboTower::startInvincible()
{
    mInvincibleTimer = 0xA;
}

void func_00131660(S_00131660* a0, al::MapObjActor* a1)
{
    s32 v = a0->unk28;
    s32 v2 = field<s32>(v, 0x98);
    if (vcall<s32>(v2, 0x1C) != 0 || vcall<s32>(v2, 0x20) != 0 || al::isSensorMapObj((al::HitSensor*)a1)) return;
    s32 v5 = field<s32>(v, 0xFC);
    sead::Vector3f* vector3f = &al::getTrans((al::LiveActor*)v);
    vcall<void>(v5, 0x0, (s32)vector3f);
}

void KuriboTowerChildNrvStacked::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    KuriboTower* tower = host->mTower;
    if (tower) tower = (KuriboTower*)tower->getLowerChild(host);
    sead::Vector3f* vector3f = &al::getFront(tower);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x5;
    vector.y = y;
    f32 turnDegree = powF(0.9f, (f32)(host->mTower->getStackIndex(host) + 1)) * 15.0f;
    al::turnFrontToDirDegreeH(host, al::getFrontPtr(host), vector, turnDegree);
    host->updateVelocity(&sKuriboTowerChildWalkerStateParam);
    host->followLowerChild();
    if (!al::isSklAnimPlaying(host->mTower->getBottomChild(), "RunBottom", 0)) {
        if (!al::isSklAnimPlaying(host->mTower->getBottomChild(), "WalkBottom", 0)) {
            if (!al::isSklAnimPlaying(host->mTower->getBottomChild(), "WaitBottom", 0)) {
                if ((al::isSklAnimPlaying(host->mTower->getBottomChild(), "SurpriseBottom", 0) || al::isSklAnimPlaying(host->mTower->getBottomChild(), "JumpStart", 0) || al::isSklAnimPlaying(host->mTower->getBottomChild(), "AttackStart", 0)) && !al::isSklAnimPlaying(host, "Surprise", 0)) al::tryStartAction(host, "Surprise");
            } else if (!al::isSklAnimPlaying(host, "Wait", 0)) {
                al::tryStartAction(host, "Wait");
            }
        } else if (!al::isSklAnimPlaying(host, "Walk", 0)) {
            al::tryStartAction(host, "Walk");
        }
    } else if (!al::isSklAnimPlaying(host, "Run", 0)) {
        al::tryStartAction(host, "Run");
    }
    if ((host->mTower->isBottom(host) && al::isOnGround(host, 2)) || host->mTower->isOnLowerChild(host)) return;
    al::setNerve(host, &sKuriboTowerChildNrvFall);
}

bool KuriboTowerChild::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sKuriboTowerChildNrvPressDown) && !al::isNerve(this, &sKuriboTowerChildNrvBlowDown) && !al::isNerve(this, &sKuriboTowerChildNrvHipDropPressDown) && !al::isSensorEnemyBody(self)) {
        if (!al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 0.7f)) {
            KuriboTower* tower = mTower;
            if (!tower || !tower->isNotInvincible()) return false;
            if (!rp::isMsgEnemyAttack(msg)) {
                if (rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sKuriboTowerChildNrvBlowDown)) {
                    if (al::isMsgKickStoneAttack(msg)) mKickStoneSensor = other;
                    mTower->removeChild(this);
                    al::invalidateClipping(this);
                    return true;
                }
                if (!al::isSensorPlayer(other)) return false;
                if (mTower->isTop(this)) {
                    if (rp::isMsgPlayerTrample(msg, other, self)) {
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        mTower->removeChild(this);
                        al::invalidateClipping(this);
                        al::setNerve(this, &sKuriboTowerChildNrvPressDown);
                        return true;
                    }
                    if (rp::isMsgPlayerHipDropAll(msg)) {
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        mTower->removeChild(this);
                        al::invalidateClipping(this);
                        al::setNerve(this, &sKuriboTowerChildNrvHipDropPressDown);
                        return true;
                    }
                    if (!al::isMsgPlayerKick(msg) || !rp::isPlayerHipDrop(other)) return false;
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    func_00131660((S_00131660*)other, (al::MapObjActor*)self);
                    mTower->removeChild(this);
                    al::invalidateClipping(this);
                    al::setNerve(this, &sKuriboTowerChildNrvHipDropPressDown);
                    return false;
                }
                isReceived = mTower->calcPressedNum();
                if (isReceived != 0) {
                    if (!al::isMsgPlayerKick(msg) || !rp::isPlayerHipDrop(other)) return false;
                    s32 i = 0;
                    while (!mTower->isTop(this)) {
                        al::sendMsgPlayerKick(al::getHitSensor(mTower->getTopChild(), "Body"), other);
                        i++;
                        if (i >= 0xA) break;
                    }
                    if (!mTower->isTop(this)) return false;
                    return receiveMsg(msg, other, self);
                }
            } else {
                mTower->removeChild(this);
                al::invalidateClipping(this);
                al::startHitReaction(this, "EnemyAttack", &other->mPosition);
                rp::startHitReactionBlowHitByMsg(msg, this, other, self);
                mStateBlowDown->setBlowDirFromSensor(other);
                mStateBlowDown->mMsg = msg;
                mTower->startInvincible();
                al::setNerve(this, &sKuriboTowerChildNrvBlowDown);
                isReceived = 1;
            }
            return isReceived;
        }
        return true;
    }
    return false;
}

void KuriboTowerChildNrvWalkRail::execute(al::NerveKeeper* a1)
{
    ((KuriboTowerChild*)a1->mHost)->exeWalkRail();
}

void KuriboTowerChild::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sKuriboTowerChildNrvPressDown) && !al::isNerve(this, &sKuriboTowerChildNrvBlowDown) && !al::isNerve(this, &sKuriboTowerChildNrvHipDropPressDown)) {
        if (al::isSensorEnemy(other) && !mTower->isChildSensor(other)) {
            al::HitSensor* kickStoneSensor = mKickStoneSensor;
            if (!kickStoneSensor || kickStoneSensor == other) al::sendMsgPushAndKillVelocityToTarget(this, self, other);
        } else if (al::isSensorPlayer(other) && al::isSensorEnemyAttack(self)) {
            al::sendMsg41(other, self);
            if ((!al::isSensorPlayerOnly(other) || !rp::isPlayerHipDrop(other) || mTower->calcPressedNum() <= 0) && !al::isNerve(this, &sKuriboTowerChildNrvPressDown) && !al::isNerve(this, &sKuriboTowerChildNrvBlowDown) && !al::isNerve(this, &sKuriboTowerChildNrvAttack) && (!al::isNerve(this, &sKuriboTowerChildNrvSurprise) || !al::isLessEqualStep(this, 0x14)) && rp::sendMsgEnemyAttackUnlessTrampled(other, self)) mTower->startAttackAll();
        }
    }
}

void KuriboTowerChildNrvHipDropPressDown::execute(al::NerveKeeper* a1)
{
    ((KuriboTowerChild*)a1->mHost)->exeHipDropPressDown();
}

void KuriboTowerChild::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::setNerve(this, &sKuriboTowerChildNrvStacked);
}

void KuriboTowerChild::startAttack()
{
    sead::Vector3f vector;
    if (mTower->isBottom(this)) {
        al::setNerve(this, &sKuriboTowerChildNrvAttack);
        return;
    }
    sead::Vector3f* vector3f = al::getFrontPtr(this);
    sead::Vector3f* vector3f2 = &rp::getPlayerPos();
    vector.setSub(*vector3f2, al::getTrans(this));
    *vector3f = vector;
    sead::Vector3f* vector3f3 = al::getFrontPtr(this);
    al::verticalizeVec(vector3f3, al::getGravity(this), *vector3f3);
    al::normalize(al::getFrontPtr(this));
}

void KuriboTowerChild::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KuriboTowerChild", NULL);
    initNerveStates();
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    rp::initItemCoin(this, info, 1);
    makeActorDead();
}

void KuriboTowerChild::initNerveStates()
{
    al::initNerve(this, &sKuriboTowerChildNrvStacked, 5);
    void* p = operator new(0x1C);
    void* p2 = p;
    if (p2) {
        new (p2) WalkerStateAttack(this, al::getFrontPtr(this), &sKuriboTowerChildWalkerStateParam, &sKuriboTowerChildWalkerStateAttackParam);
        p = p2;
    }
    mStateAttack = (WalkerStateAttack*)p;
    void* p3 = operator new(32);
    void* p4 = p3;
    if (p4) {
        new (p4) WalkerStateWander(this, al::getFrontPtr(this), &sKuriboTowerChildWalkerStateParam, &sKuriboTowerChildWalkerStateWanderParam);
        p3 = p4;
    }
    mStateWander = (WalkerStateWander*)p3;
    void* p5 = operator new(0x24);
    void* p6 = p5;
    if (p6) {
        new (p6) WalkerStateChase(this, al::getFrontPtr(this), &sKuriboTowerChildWalkerStateParam, &sKuriboTowerChildWalkerStateChaseParam, false);
        p5 = p6;
    }
    mStateChase = (WalkerStateChase*)p5;
    void* p7 = operator new(0x1C);
    void* p8 = p7;
    if (p8) {
        new (p8) WalkerStateFind(this, al::getFrontPtr(this), &sKuriboTowerChildWalkerStateParam, &sKuriboTowerChildWalkerStateFindParam);
        p7 = p8;
    }
    mStateFindPlayer = (WalkerStateFind*)p7;
    mStateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    al::initNerveState(this, mStateAttack, &sKuriboTowerChildNrvAttack, "state:Attack");
    al::initNerveState(this, mStateWander, &sKuriboTowerChildNrvWander, "state:Wander");
    al::initNerveState(this, mStateChase, &sKuriboTowerChildNrvChase, "state:Chase");
    al::initNerveState(this, mStateFindPlayer, &sKuriboTowerChildNrvFindPlayer, "state:FindPlayer");
    al::initNerveState(this, mStateBlowDown, &sKuriboTowerChildNrvBlowDown, "state:BlowDown");
}

KuriboTowerChild::KuriboTowerChild(const sead::SafeString& name)
    : al::LiveActor(name.cstr())
{
    mTower = NULL;
    mStateAttack = NULL;
    mStateChase = NULL;
    mStateFindPlayer = NULL;
    mStateWander = NULL;
    mStateBlowDown = NULL;
    mKickStoneSensor = NULL;
}

s32 KuriboTower::calcPressedNum()
{
    s32 i = 0;
    s32 childIndex = i;
    if (mChildGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mChildGroup->mActors[childIndex];
            if (!actors->mFlags.mIsDead && rp::isKuriboTowerChildPressed(actors)) i++;
            childIndex++;
        } while (mChildGroup->mActorNum > childIndex);
    }
    return i;
}

bool KuriboTower::isTop(al::LiveActor* child)
{
    KuriboTowerStack* stack = mStack;
    s32 topIndex = stack->mTopIndex;
    return topIndex + 1 > 0 && stack->mChildren[topIndex] == child ? 1 : 0;
}

bool KuriboTower::isOnLowerChild(al::LiveActor* child)
{
    s32 isOn;
    al::LiveActor* liveActor = NULL;
    KuriboTowerStack* stack = mStack;
    s32 i = 1;
    s32 childNum = stack->mTopIndex + 1;
    for (;;) {
        if (childNum > i) {
            if (stack->mChildren[i] == child) break;
            i++;
            continue;
        }
    L2C:;
        isOn = 0;
        return isOn;
    }
    if (field<s32>(stack, i * 4 - 0x4) == 0) goto L2C;
    sead::Vector3f* vector3f = &al::getTrans(child);
    KuriboTowerStack* stack2 = mStack;
    f32 y = vector3f->y;
    s32 childNum2 = stack2->mTopIndex + 1;
    for (s32 j = 1; childNum2 > j; j++) {
        if (stack2->mChildren[j] == child) {
            liveActor = (al::LiveActor*)field<s32>(stack2, j * 4 - 0x4);
            break;
        }
    }
    sead::Vector3f* vector3f2 = &al::getTrans(liveActor);
    if (!(y <= vector3f2->y + 114.6f)) goto L2C;
    isOn = 1;
    return isOn;
}

bool KuriboTower::isBottom(al::LiveActor* child)
{
    KuriboTowerStack* stack = mStack;
    return stack->mTopIndex + 1 > 0 && stack->mChildren[0] == child ? 1 : 0;
}

s32 KuriboTower::getStackIndex(al::LiveActor* child)
{
    KuriboTowerStack* stack = mStack;
    s32 childNum = stack->mTopIndex + 1;
    for (s32 i = 0; childNum > i; i++) {
        if (stack->mChildren[i] == child) return i;
    }
    return -1;
}

bool KuriboTower::isChildSensor(al::HitSensor* sensor)
{
    bool isFound = al::isSensorEnemy(sensor);
    if (isFound) {
        s32 i = 0;
        for (;;) {
            KuriboTowerStack* stack = mStack;
            if (stack->mTopIndex + 1 <= i) return false;
            if (al::getHitSensor(stack->mChildren[i], "Body") == sensor || al::getHitSensor(mStack->mChildren[i], "Attack") == sensor) break;
            i++;
        }
        isFound = true;
    }
    return isFound;
}

f32 KuriboTower::calcPressedHeight(al::LiveActor* child)
{
    s32 i = 0;
    s32 childIndex = i;
    if (mChildGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mChildGroup->mActors[childIndex];
            if (child == actors) break;
            if (!actors->mFlags.mIsDead && rp::isKuriboTowerChildPressed(actors)) i++;
            childIndex++;
        } while (mChildGroup->mActorNum > childIndex);
    }
    return (f32)i * 20.0f;
}

bool KuriboTower::isNotInvincible()
{
    return mInvincibleTimer == 0 ? 1 : 0;
}

bool KuriboTower::tryNextRailPoint(al::LiveActor* child, f32 distance)
{
    bool v = mRailPoints->isNearPoint(child, distance);
    if (v) {
        mRailPoints->next();
        v = true;
    }
    return v;
}

KuriboTowerChild* KuriboTower::getTopChild()
{
    KuriboTowerStack* stack = mStack;
    s32 topIndex = stack->mTopIndex;
    return topIndex + 1 > 0 ? stack->mChildren[topIndex] : NULL;
}

void KuriboTowerChildNrvPressDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    f32 z;
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "PressDown");
        al::setVelocityZero(host);
    }
    if (host->mTower->getBottomChild()) {
        sead::Vector3f* vector3f = &al::getTrans(host->mTower->getBottomChild());
        f32 x13 = vector3f->x;
        al::getTransPtr(host)->x = x13;
        sead::Vector3f* vector3f2 = &al::getTrans(host->mTower->getBottomChild());
        z = vector3f2->z;
        al::getTransPtr(host)->z = z;
    }
    rp::tryAppearCountUpCoinAtStep7(host);
    if (al::isActionEnd(host)) {
        al::startHitReactionPressDown(host);
        sead::Vector3f* vector3f3 = &al::getGravity(host);
        f32 x30 = -vector3f3->y;
        f32 x31 = -vector3f3->z;
        vector.x = -vector3f3->x;
        vector.y = x30;
        vector.z = x31;
        rp::appearPopCoin(host, al::getTrans(host), vector, false);
        host->kill();
    }
}

void KuriboTowerChildNrvFall::execute(al::NerveKeeper* a1)
{
    const char* fallActionName;
    const char* landActionName;
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mTower->isBottom(host)) {
            fallActionName = "FallLoopBottom";
        } else {
            fallActionName = "FallLoop";
        }
        al::tryStartAction(host, fallActionName);
    }
    host->updateVelocity(&sKuriboTowerChildWalkerStateParam);
    host->followLowerChild();
    sead::Vector3f* vector3f = al::getVelocityPtr(host);
    al::parallelizeVec(vector3f, al::getGravity(host), *vector3f);
    if ((!host->mTower->isBottom(host) || !al::isOnGround(host, 2)) && !host->mTower->isOnLowerChild(host)) return;
    if (host->mTower->isBottom(host)) {
        landActionName = "LandBottom";
    } else {
        landActionName = "Land";
    }
    al::tryStartAction(host, landActionName);
    al::setNerve(host, &sKuriboTowerChildNrvLand);
}

void KuriboTowerChildNrvLand::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    host->updateVelocity(&sKuriboTowerChildWalkerStateParam);
    host->followLowerChild();
    if (!al::isActionEnd(host)) return;
    if (!host->mTower->isBottom(host)) {
        al::setNerve(host, &sKuriboTowerChildNrvStacked);
        return;
    }
    al::setNerve(host, &sKuriboTowerChildNrvWander);
}

void KuriboTowerChildNrvChase::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::updateNerveStateAndNextNerve(host, &sKuriboTowerChildNrvWander)) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        host->mStateWander->setWanderCenter(*vector3f);
    }
    host->mTower->reflectAtWall(host);
}

void KuriboTowerChildNrvAttack::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::updateNerveStateAndNextNerve(host, &sKuriboTowerChildNrvWander)) return;
    host->mTower->reflectAtWall(host);
}

void KuriboTowerChildNrvWander::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    al::updateNerveState(host);
    host->mTower->reflectAtWall(host);
    KuriboTower* tower = host->mTower;
    if (tower && al::isExistRail(tower)) {
        al::setNerve(host, &sKuriboTowerChildNrvWalkRail);
        return;
    }
    if (!al::isOnGround(host, 2)) {
        al::setNerve(host, &sKuriboTowerChildNrvFall);
        return;
    }
    if (!rp::isPlayerStatueOnGround() && ((host->mTower->isExistArea() && rp::isPlayerInAreaObj((S_0026F5E4*)host->mTower)) || !host->mTower->isExistArea()) && rp::isFindPlayer(host, al::getFront(host), &sKuriboTowerChildWalkerStateParam)) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        f32 y = vector3f->y;
        sead::Vector3f* vector3f2 = &al::getTrans(host);
        if (vector3f2->y + 90.0f > y) al::setNerve(host, &sKuriboTowerChildNrvFindPlayer);
    }
}

void KuriboTowerChildNrvBlowDown::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::isFirstStep(host)) al::showShadow(host);
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void KuriboTowerChildNrvSurprise::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "SurpriseBottom");
        sead::Vector3f* vector3f = al::getVelocityPtr(host);
        al::parallelizeVec(vector3f, al::getGravity(host), *vector3f);
    }
    host->updateVelocity(&sKuriboTowerChildWalkerStateParam);
    if (al::isActionEnd(host)) {
        al::setNerve(host, &sKuriboTowerChildNrvWander);
        return;
    }
    if (al::isOnGround(host, 2)) return;
    al::setNerve(host, &sKuriboTowerChildNrvFall);
}

void KuriboTowerChildNrvFindPlayer::execute(al::NerveKeeper* a1)
{
    KuriboTowerChild* host = (KuriboTowerChild*)a1->mHost;
    if (al::updateNerveStateAndNextNerve(host, &sKuriboTowerChildNrvChase)) return;
    host->mTower->reflectAtWall(host);
}
