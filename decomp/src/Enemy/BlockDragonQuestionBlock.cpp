#include "Enemy/BlockDragonQuestionBlock.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BlockDragon.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemType.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/WindowConfirmStart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/BlockDragonQuestionBlockNrvAfter.hpp"
#include "Library/Nerve/BlockDragonQuestionBlockNrvBefore.hpp"
#include "Library/Nerve/BlockDragonQuestionBlockNrvDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool BlockDragonQuestionBlock::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    f32 y;
    bool v23;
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
                    sead::Vector3f* vector3f = rp::getPlayerVelocity();
                    if (vector3f->y > 5.0f) goto L5E;
                }
                if (!rp::isMsgRollingAttack15(msg) && !al::isMsg9(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgKickKouraReflect(msg)) {
                    v3 = al::isMsgKickStoneAttack(msg);
                    if (!v3) return v3;
                }
            }
        L5E:;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            rp::startHitReactionBlowHitByMsg(msg, this, other, self);
            if (al::isMsg3(msg)) al::startHitReactionBlowHitDirect(this, other, self);
            mBlockDragon->startDamage();
            al::startHitReactionDeath(this);
            al::BreakModel* breakModel = mBreakModel;
            breakModel->appear();
            sead::Vector3f* vector3f2 = &al::getTrans(this);
            f32 x34 = vector3f2->x;
            y = vector3f2->y;
            vector.z = vector3f2->z;
            vector.x = x34;
            vector.y = y;
            if (mItemType == cItemType_Coin) vector.setAdd(vector, sBlockDragonCoinOffset);
            sead::Quatf* quatf = &al::getQuat(this);
            rp::appearItemPopUpAbove(mItemType, this, vector, *quatf);
            const char* itemAppearSeName = mItemAppearSeName;
            if (itemAppearSeName) al::startSeByName(&((al::IUseAudioKeeper&)*this), itemAppearSeName);
            al::setNerve(this, &sBlockDragonQuestionBlockNrvAfter);
            if (!al::isMsg3(msg)) {
                v23 = mBlockDragon->isAllBodyBroken();
            } else {
                v23 = true;
            }
            return v23;
        }
    } else {
        v3 = false;
    }
    return v3;
}

void BlockDragonQuestionBlock::startDown()
{
    al::onDrawClipping(this);
    al::setNerve(this, &sBlockDragonQuestionBlockNrvDown);
}

void BlockDragonQuestionBlock::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!isDown() && !isBroken()) {
        if (al::isSensorEnemyBody(self)) {
            al::sendMsg42(other, self);
            return;
        }
        if (al::isSensorEnemyAttack(self) && al::isSensorPlayer(other)) al::sendMsgEnemyAttack(other, self);
    }
}

bool BlockDragonQuestionBlock::isDown()
{
    bool v;
    if (!mFlags.mIsDead) {
        v = al::isNerve(this, &sBlockDragonQuestionBlockNrvDown);
        if (!v) return v;
    }
    v = true;
    return v;
}

bool BlockDragonQuestionBlock::isBroken()
{
    return al::isNerve(this, &sBlockDragonQuestionBlockNrvAfter);
}

void BlockDragonQuestionBlock::init(const al::ActorInitInfo& info)
{
    s32 v8;
    al::initActorWithArchiveName(this, info, "BlockDragonQuestionBlock", NULL);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    switch (mItemType + 1) {
    case 3:
        v8 = 1;
        break;
    case 4:
        v8 = 0xD;
        break;
    case 5:
        v8 = 0xF;
        break;
    case 6:
        v8 = 0x11;
        break;
    case 7:
        v8 = 0xB;
        break;
    case 8:
        v8 = 0x18;
        break;
    case 0: case 1: case 2: default:
        v8 = 0;
        break;
    }
    mItemType = (ItemType)v8;
    rp::initItem(this, info, (ItemType)v8);
    mItemAppearSeName = rp::getItemAppearSeName(mItemType, 1);
    al::initNerve(this, &sBlockDragonQuestionBlockNrvBefore, 0);
    al::offCollide(this);
    al::BreakModel* p = new al::BreakModel(this, "\203\165\203\215\203\142\203\116\203\150\203\211\203\123\203\223\201\110\203\165\203\215\203\142\203\116(\211\363\202\352\203\202\203\146\203\213)" /* ブロックドラゴン？ブロック(壊れモデル) */, "BlockDragonQuestionBlockBreak", NULL, "Break");
    mBreakModel = p;
    vcall<void>(p, 0x4, (s32)&info);
    makeActorAppeared();
}

void BlockDragonQuestionBlockNrvDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    BlockDragonQuestionBlock* host = (BlockDragonQuestionBlock*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityJump(host, 35.0f);
        f32 x9 = al::getRandom(-3.0f, 3.0f);
        vector.x = 0.0f;
        vector.y = x9;
        vector.z = 0.0f;
        al::addVelocity(host, vector);
        al::onCollide(host);
        al::onDrawClipping(host);
    }
    al::isOnGround(host, 0);
    al::addVelocityToGravity(host, 3.5f);
    al::scaleVelocity(host, 0.98f);
    if (!al::isOnGround(host, 0)) {
        if (!al::isGreaterEqualStep(host, 0x14)) return;
        al::startHitReactionDeath(host);
        if (!host->mBlockDragon->isDown()) goto L4B;
    } else {
        al::startHitReactionOnGround(host);
        al::startHitReactionDeath(host);
        if (!host->mBlockDragon->isDown()) goto L4B;
    }
    host->mBlockDragon->appearCoin(host);
L4B:;
    host->kill();
}

BlockDragonQuestionBlock::BlockDragonQuestionBlock(const sead::SafeString& name, s32 itemType)
    : al::MapObjActor(name)
{
    mBlockDragon = NULL;
    mBreakModel = NULL;
    mItemType = (ItemType)itemType;
    mItemAppearSeName = NULL;
    mFireBallHitInterval = 0;
}

void BlockDragonQuestionBlockNrvBefore::execute(al::NerveKeeper* a1)
{
    BlockDragonQuestionBlock* host = (BlockDragonQuestionBlock*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Before");
    s32 fireBallHitInterval = host->mFireBallHitInterval;
    if (fireBallHitInterval > 0) host->mFireBallHitInterval = fireBallHitInterval - 1;
}

void BlockDragonQuestionBlockNrvAfter::execute(al::NerveKeeper* a1)
{
    BlockDragonQuestionBlock* host = (BlockDragonQuestionBlock*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "After");
    al::startHitReactionDeath(host);
    al::BreakModel* breakModel = host->mBreakModel;
    breakModel->appear();
    al::invalidateShadow(host, "Body");
}
