#include "Enemy/BlockDragonHead.hpp"

#include "Enemy/BlockDragon.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BlockDragonHeadNrvDamage.hpp"
#include "Library/Nerve/BlockDragonHeadNrvDown.hpp"
#include "Library/Nerve/BlockDragonHeadNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/RestartObj.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

bool BlockDragonHead::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v2;
    if (isDown()) {
        v2 = false;
    } else {
        if (!al::isMsgPlayerFireBallAttack(msg)) {
            if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgKickKouraReflect(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg)) {
                v2 = al::isMsgPlayerInvincibleAttack(msg);
                if (!v2) return v2;
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReactionBlowHitDirect(this, other, self);
                mBlockDragon->startDown();
            } else {
                rp::startHitReactionAttackerByMsg(msg, other, self);
            }
            return true;
        }
        if (mFireBallHitInterval == 0) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            mFireBallHitInterval = 0xA;
        }
        rp::reflectFireBall(other, self);
        v2 = false;
    }
    return v2;
}

void BlockDragonHead::startDown()
{
    if (isDown()) return;
    al::onDrawClipping(this);
    al::setNerve(this, &sBlockDragonHeadNrvDown);
}

void BlockDragonHead::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!isDown()) {
        if (al::isSensorEnemyBody(self)) {
            al::sendMsg41(other, self);
            al::sendMsg42(other, self);
            return;
        }
        if (al::isSensorEnemyAttack(self) && al::isSensorPlayer(other)) al::sendMsgEnemyAttack(other, self);
    }
}

bool BlockDragonHead::isDown()
{
    bool v;
    if (!mFlags.mIsDead) {
        v = al::isNerve(this, &sBlockDragonHeadNrvDown);
        if (!v) return v;
    }
    v = true;
    return v;
}

void BlockDragonHead::startDamage()
{
    if (isDown()) return;
    al::setNerve(this, &sBlockDragonHeadNrvDamage);
}

void BlockDragonHead::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BlockDragonHead", NULL);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::initNerve(this, &sBlockDragonHeadNrvWait, 0);
    al::offCollide(this);
    makeActorAppeared();
}

void BlockDragonHead::control()
{
    s32 fireBallHitInterval = mFireBallHitInterval;
    if (fireBallHitInterval > 0) mFireBallHitInterval = fireBallHitInterval - 1;
}

void BlockDragonHeadNrvDown::execute(al::NerveKeeper* a1)
{
    ((BlockDragonHead*)a1->mHost)->exeDown();
}

BlockDragonHead::BlockDragonHead(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mBlockDragon = NULL;
    mFireBallHitInterval = 0;
}

void BlockDragonHeadNrvWait::execute(al::NerveKeeper* a1)
{
    BlockDragonHead* host = (BlockDragonHead*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void BlockDragonHeadNrvDamage::execute(al::NerveKeeper* a1)
{
    BlockDragonHead* host = (BlockDragonHead*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Damage");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBlockDragonHeadNrvWait);
}
