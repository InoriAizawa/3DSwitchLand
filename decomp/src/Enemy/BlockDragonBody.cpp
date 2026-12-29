#include "Enemy/BlockDragonBody.hpp"

#include "Enemy/BlockDragon.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/BlockDragonBodyNrvAfter.hpp"
#include "Library/Nerve/BlockDragonBodyNrvBefore.hpp"
#include "Library/Nerve/BlockDragonBodyNrvDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

bool BlockDragonBody::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v3;
    if (!isDown() && !isBroken()) {
        v3 = al::isSensorEnemyBody(self);
        if (v3) {
            if (al::isMsgPlayerFireBallAttack(msg)) {
                if (mFireBallHitInterval == 0) {
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    mFireBallHitInterval = 0xA;
                }
                rp::reflectFireBall(other, self);
                return false;
            }
            if (!al::isMsgPlayerInvincibleAttack(msg)) {
                if (al::isMsg3(msg)) {
                    sead::Vector3f* playerVelocity = rp::getPlayerVelocity();
                    if (playerVelocity->y > 5.0f) goto L5B;
                }
                if (!rp::isMsgRollingAttack15(msg) && !al::isMsg9(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickKouraReflect(msg)) {
                    v3 = al::isMsgKickStoneAttack(msg);
                    if (!v3) return v3;
                }
            }
        L5B:;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
            if (al::isMsg3(msg)) al::startHitReactionBlowHitDirect(this, other, self);
            mBlockDragon->startDamage();
            al::setNerve(this, &sBlockDragonBodyNrvAfter);
            if (!al::isMsg3(msg)) return mBlockDragon->isAllBodyBroken();
            v3 = true;
        }
    } else {
        v3 = false;
    }
    return v3;
}

void BlockDragonBody::startDown()
{
    al::onDrawClipping(this);
    al::setNerve(this, &sBlockDragonBodyNrvDown);
}

void BlockDragonBody::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!isDown() && !isBroken()) {
        if (al::isSensorEnemyBody(self)) {
            al::sendMsg42(other, self);
            return;
        }
        if (al::isSensorEnemyAttack(self) && al::isSensorPlayer(other)) al::sendMsgEnemyAttack(other, self);
    }
}

bool BlockDragonBody::isDown()
{
    bool v;
    if (!mFlags.mIsDead) {
        v = al::isNerve(this, &sBlockDragonBodyNrvDown);
        if (!v) return v;
    }
    v = true;
    return v;
}

bool BlockDragonBody::isBroken()
{
    return al::isNerve(this, &sBlockDragonBodyNrvAfter);
}

void BlockDragonBody::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BlockDragonBody", NULL);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::initNerve(this, &sBlockDragonBodyNrvBefore, 0);
    al::offCollide(this);
    al::BreakModel* p = new al::BreakModel(this, "\203\165\203\215\203\142\203\116\203\150\203\211\203\123\203\223\223\267\221\314(\211\363\202\352\203\202\203\146\203\213)" /* ブロックドラゴン胴体(壊れモデル) */, "BlockDragonBodyBreak", NULL, "Break");
    mBreakModel = p;
    vcall<void>(p, 0x4, (s32)&info);
    makeActorAppeared();
}

void BlockDragonBodyNrvDown::execute(al::NerveKeeper* a1)
{
    ((BlockDragonBody*)a1->mHost)->exeDown();
}

BlockDragonBody::BlockDragonBody(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mBlockDragon = NULL;
    mBreakModel = NULL;
    mFireBallHitInterval = 0;
}

void BlockDragonBodyNrvBefore::execute(al::NerveKeeper* a1)
{
    BlockDragonBody* host = (BlockDragonBody*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Before");
    s32 fireBallHitInterval = host->mFireBallHitInterval;
    if (fireBallHitInterval > 0) host->mFireBallHitInterval = fireBallHitInterval - 1;
}

void BlockDragonBodyNrvAfter::execute(al::NerveKeeper* a1)
{
    BlockDragonBody* host = (BlockDragonBody*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "After");
    al::startHitReactionDeath(host);
    al::BreakModel* breakModel = host->mBreakModel;
    breakModel->appear();
    al::invalidateShadow(host, "Body");
}
