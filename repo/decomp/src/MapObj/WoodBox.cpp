#include "MapObj/WoodBox.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemType.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WoodBoxNrvBreak.hpp"
#include "Library/Nerve/WoodBoxNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

bool rp::isSensorHeightInRange(al::HitSensor* other, al::HitSensor* self, f32 height)
{
    sead::Vector3f* otherTrans = &al::getActorTrans(other);
    f32 otherY = otherTrans->y;
    sead::Vector3f* selfTrans = &al::getActorTrans(self);
    f32 heightDiff = otherY - selfTrans->y;
    return heightDiff > -20.0f && height * 0.9f > heightDiff ? 1 : 0;
}

bool WoodBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    const char* actionName;
    al::LiveActor* breakModel;
    if (al::isNerve(this, &sWoodBoxNrvBreak)) {
        isReceived = false;
    } else {
        if ((!al::isMsgPlayerTailAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) || !rp::isSensorHeightInRange(other, self, 150.0f)) {
            if (!al::isMsgPlayerRollingAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgKickKouraAttack(msg) && !al::isMsgGororiAttack(msg) && !al::isMsg53(msg) && !al::isMsgGororiBigAttack(msg) && !al::isMsgPlayerInvincibleTouch(msg) && !al::isMsg21(msg)) {
                isReceived = rp::isMsgHipDrop5Or8(msg);
                if (!isReceived) return isReceived;
            }
            al::invalidateCollisionParts(this);
            rp::startHitReactionBlowHitByMsg(msg, this);
            rp::appearBreakModel(mBreakModel);
            if (mIsInWater) goto L28;
            if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsg50(msg)) goto L84;
        } else {
            al::invalidateCollisionParts(this);
            rp::startHitReactionBlowHitByMsg(msg, this);
            rp::appearBreakModel(mBreakModel);
            if (mIsInWater) goto L28;
            if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsg50(msg)) goto L84;
        }
        actionName = "BreakFire";
        breakModel = mBreakModel;
        goto L39;
    L84:;
        actionName = "Break";
        breakModel = mBreakModel;
    L39:;
        al::tryStartAction(breakModel, actionName);
        goto L3A;
    L28:;
        al::tryStartAction(mBreakModel, "BreakWater");
    L3A:;
        al::setNerve(this, &sWoodBoxNrvBreak);
        isReceived = true;
    }
    return isReceived;
}

void WoodBox::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "WoodBox", NULL);
    al::initNerve(this, &sWoodBoxNrvWait, 0);
    mIsInWater = al::isInWater(al::getTrans(this));
    rp::initShadowByArg4AndArg5(this, info, &mShadowSize);
    if (al::tryGetArg0(&mIsLeaveTrace, info)) {
        mIsLeaveTrace = false;
    } else {
        WoodBoxTrace* trace = new WoodBoxTrace("WoodBoxTrace");
        mTrace = trace;
        vcall<void>(trace, 0x4, (s32)&info);
    }
    mBreakModel = al::createBreakModel(this, info, NULL, NULL);
    mItemType = rp::initItemByObjectName(this, info, "WoodBox");
    makeActorAppeared();
}

WoodBox::WoodBox(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBreakModel = NULL;
    mTrace = NULL;
    mItemType = cItemType_None;
    mIsInWater = false;
    mIsLeaveTrace = true;
    mShadowSize.x = 0.0f;
    mShadowSize.y = 0.0f;
    mShadowSize.z = 0.0f;
}

void WoodBoxNrvWait::execute(al::NerveKeeper* a1)
{

}

void WoodBoxNrvBreak::execute(al::NerveKeeper* a1)
{
    WoodBox* host = (WoodBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjWoodBoxBreak");
        sead::Quatf* actorQuat = &al::getQuat(host);
        sead::Vector3f* actorTrans = &al::getTrans(host);
        rp::appearItemPopUpAbove(host->mItemType, host, *actorTrans, *actorQuat);
        rp::startItemAppearSe(host->mItemType, host);
        if (host->mIsLeaveTrace) {
            WoodBoxTrace* trace = host->mTrace;
            trace->appear();
        }
        host->kill();
    }
}
