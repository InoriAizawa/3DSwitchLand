#include "MapObj/BlockBrick.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/Coin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockBrickNrvBreak.hpp"
#include "Library/Nerve/BlockBrickNrvPunch.hpp"
#include "Library/Nerve/BlockBrickNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchDeadOn.hpp"
#include "MapObj/SnowCover.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool BlockBrick::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mFlags.mIsDead) {
        bool isAccepted = al::isNerve(this, &sBlockBrickNrvWait);
        if (isAccepted) {
            if (!al::isMsgUpperPunch(msg)) {
                if (!rp::isMsgHipDrop5Or8(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f) && !al::isMsgPlayerRollingAttack(msg)) {
                    if (!al::isMsg53(msg) && !al::isMsg34(msg)) {
                        isAccepted = al::isMsg21(msg);
                        if (!isAccepted) return isAccepted;
                    }
                    SnowCover* snowCover = mSnowCover;
                    if (snowCover) rp::tryBreakSnow(snowCover);
                } else {
                    SnowCover* snowCover2 = mSnowCover;
                    if (snowCover2) rp::tryBreakSnow(snowCover2);
                    if (rp::isPlayerFigureMini()) {
                        if (!rp::isMsgHipDrop5Or8(msg)) {
                            al::tryStartAction(this, "Reaction");
                            return false;
                        }
                        al::tryStartAction(this, "ReactionHipDrop");
                        return false;
                    }
                }
                rp::tryStartHitReactionByTailAttack(msg, self, other);
                rp::appearBreakModel(mBreakModel);
                al::invalidateCollisionParts(this);
                al::invalidateClipping(this);
                al::setNerve(this, &sBlockBrickNrvBreak);
                return true;
            }
            SnowCover* snowCover3 = mSnowCover;
            if (snowCover3) rp::tryBreakSnow(snowCover3);
            if (!rp::isPlayerFigureMini()) {
                rp::appearBreakModel(mBreakModel);
                al::invalidateClipping(this);
                al::setNerve(this, &sBlockBrickNrvPunch);
                return true;
            }
            al::tryStartAction(this, "Reaction");
            Coin* coin = mCoin;
            if (coin && !coin->mFlags.mIsDead && mCoinTimer <= 0) mCoinTimer = 1;
            isAccepted = true;
        }
        return isAccepted;
    }
    return false;
}

void BlockBrick::init(const al::ActorInitInfo& info)
{
    sead::Vector3f coinTrans;
    s32 isSnowCover[1];
    sead::Quatf coinQuat;
    bool isShadowOn = rp::isEnableShadowByArg5(info);
    if (!isShadowOn) {
        al::initActorWithArchiveName(this, info, "BlockBrick", "NoShadow");
    } else {
        al::initActorWithArchiveName(this, info, "BlockBrick", NULL);
    }
    al::initNerve(this, &sBlockBrickNrvWait, 0);
    mIsInWater = al::isInWater(al::getTrans(this));
    al::BreakModel* breakModel = new al::BreakModel(this, "\203\214\203\223\203\113\203\165\203\215\203\142\203\116\211\363\202\352\203\202\203\146\203\213" /* レンガブロック壊れモデル */, "BlockBrickBreak", NULL, mIsInWater ? "BreakWater" : "Break");
    mBreakModel = breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    al::tryStartAction(this, "Wait");
    rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
    bool isWithCoin = al::isObjectName(info, "BlockBrickWithCoin");
    if (isWithCoin) {
        Coin* newCoin = new Coin("\203\214\203\223\203\113\203\165\203\215\203\142\203\116\217\343\202\314\203\122\203\103\203\223" /* レンガブロック上のコイン */);
        mCoin = newCoin;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)newCoin, info);
        rp::initItemCountUpCoin(this, info, 1);
        sead::Quatf* quatf = &al::getQuat(this);
        f32 x56 = quatf->x;
        f32 y = quatf->y;
        f32 z = quatf->z;
        coinQuat.w = quatf->w;
        coinQuat.x = x56;
        coinQuat.y = y;
        coinQuat.z = z;
        sead::Vector3f* vector3f = &al::getTrans(this);
        f32 x57 = vector3f->x;
        f32 y2 = vector3f->y;
        coinTrans.z = vector3f->z;
        coinTrans.x = x57;
        coinTrans.y = y2;
        coinTrans.y = y2 + 100.0f;
        mCoin->setInitPose(coinQuat, coinTrans);
        Coin* coin7 = mCoin;
        coin7->appear();
    }
    field<u8>(isSnowCover, 0x0) = 0;
    al::tryGetArg3((bool*)isSnowCover, info);
    if (field<u8>(isSnowCover, 0x0) != 0) {
        al::initSubActorKeeperNoFile(this, info, 1);
        mSnowCover = new SnowCover("SnowCoverBlock");
        sead::Matrix34f* baseMtx = getBaseMtx();
        mSnowCover->initPartsModel(this, info, "SnowCoverBlock", baseMtx);
        al::registerSubActorSyncClipping(this, mSnowCover);
    }
    bool isAppearLater = al::trySyncStageSwitchAppearOnly(this);
    if (!isAppearLater) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

BlockBrick::BlockBrick(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mBreakModel = NULL;
    mCoin = NULL;
    mCoinTimer = 0;
    mIsInWater = false;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
    mSnowCover = NULL;
}

void BlockBrick::kill()
{
    if (mBreakModel->mFlags.mIsDead) rp::appearBreakModel(mBreakModel);
    al::startHitReactionBreak(this);
    if (al::isOnSwitchDeadOn(&((al::IUseStageSwitch&)*this))) al::onSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::LiveActor::kill();
}

bool rp::isEnableShadowByArg5(const al::ActorInitInfo& info)
{
    f32 arg;
    arg = 100.0f;
    al::tryGetArg5(&arg, info);
    f32 shadowRate = arg * 0.01f;
    arg = shadowRate;
    return shadowRate > 0.0f ? 1 : 0;
}

void Coin::setInitPose(const sead::Quatf& quat, const sead::Vector3f& trans)
{
    al::setQuat(this, quat);
    al::setTrans(this, trans);
    rp::moveTransLocalUp70(this);
    sead::Quatf* quatf = &al::getQuat(this);
    f32 quatX = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    mInitialQuat.w = quatf->w;
    mInitialQuat.x = quatX;
    mInitialQuat.y = y;
    mInitialQuat.z = z;
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 transX = vector3f->x;
    f32 y2 = vector3f->y;
    mInitialTrans.z = vector3f->z;
    mInitialTrans.x = transX;
    mInitialTrans.y = y2;
}

void BlockBrickNrvBreak::execute(al::NerveKeeper* a1)
{
    BlockBrick* host = (BlockBrick*)a1->mHost;
    host->kill();
}

void BlockBrickNrvWait::execute(al::NerveKeeper* a1)
{
    BlockBrick* host = (BlockBrick*)a1->mHost;
    s32 coinTimer = host->mCoinTimer;
    if (coinTimer > 0) {
        host->mCoinTimer = coinTimer - 1;
        if (coinTimer == 1) {
            Coin* coin = host->mCoin;
            coin->kill();
            rp::appearItemCountUpCoin(host, al::getTrans(host->mCoin));
        }
    }
}

void BlockBrickNrvPunch::execute(al::NerveKeeper* a1)
{
    BlockBrick* host = (BlockBrick*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0)) return;
    Coin* coin = host->mCoin;
    if (coin && !coin->mFlags.mIsDead && host->mCoinTimer <= 0) {
        Coin* coin2 = host->mCoin;
        coin2->kill();
        rp::appearItemCountUpCoin(host, al::getTrans(host->mCoin));
    }
    host->kill();
}
