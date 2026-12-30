#include "MapObj/UpperBlock.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixMake.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/UpperBlockNrvReaction.hpp"
#include "Library/Nerve/UpperBlockNrvWait.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvAppear.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvDisappear.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvOff.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvOn.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/SnowCover.hpp"
#include "MapObj/VisibleSwitchMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool UpperBlock::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isNerve(this, &sUpperBlockNrvWait);
    if (v) {
        if (al::isMsgUpperPunch(msg) || al::isMsg21(msg) || (rp::isMsgPlayerTailAttackBelow(msg, other, self, 50.0f) && mTailAttackTimer == 0)) {
            SnowCover* snowCover = mSnowCover;
            if (snowCover) rp::tryBreakSnow(snowCover);
            if (al::isMsgPlayerTailAttack(msg)) mTailAttackTimer = 7;
            al::setNerve(this, &sUpperBlockNrvReaction);
            return true;
        }
        v = false;
    }
    return v;
}

void UpperBlock::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    s32 b18[1];
    al::initActor(this, info);
    al::initNerve(this, &sUpperBlockNrvWait, 0);
    field<u8>(b18, 0x0) = 0;
    al::tryGetArg3((bool*)b18, info);
    if (field<u8>(b18, 0x0) != 0) {
        al::initSubActorKeeperNoFile(this, info, 1);
        mSnowCover = new SnowCover("SnowCoverBlock");
        ::copyMatrix(&mSnowCoverMtx, getBaseMtx());
        vector2 = *&sead::Vector3f::ez;
        al::calcFrontDir(&vector2, this);
        al::makeMtxRotateUpFront(&mSnowCoverMtx, sead::Vector3f::ey, vector2);
        mSnowCoverMtx.m[0][3] += 0.0f;
        mSnowCoverMtx.m[1][3] += -50.0f;
        mSnowCoverMtx.m[2][3] += 0.0f;
        mSnowCover->initPartsModel(this, info, "SnowCoverBlock", &mSnowCoverMtx);
        al::registerSubActorSyncClipping(this, mSnowCover);
    }
    rp::initShadowByArg4AndArg5(this, info, NULL);
    makeActorAppeared();
}

void UpperBlockNrvReaction::execute(al::NerveKeeper* a1)
{
    ((UpperBlock*)a1->mHost)->exeReaction();
}

UpperBlock::UpperBlock(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mStartTrans.x = 0.0f;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    mTailAttackTimer = 0;
    mSnowCover = NULL;
    nn::math::MTX34Copy(&mSnowCoverMtx, &sIdentityMatrix34);
}

void VisibleSwitchMapParts::onSwitchOn()
{
    if (al::isNerve(this, &sVisibleSwitchMapPartsNrvDisappear) || al::isNerve(this, &sVisibleSwitchMapPartsNrvOff)) {
        al::invalidateClipping(this);
        al::setNerve(this, &sVisibleSwitchMapPartsNrvAppear);
        if (mFlags.mIsHideModel) al::showModel(this);
    }
}

void VisibleSwitchMapParts::onSwitchOff()
{
    if (!al::isNerve(this, &sVisibleSwitchMapPartsNrvAppear) && !al::isNerve(this, &sVisibleSwitchMapPartsNrvOn)) return;
    al::invalidateClipping(this);
    al::setNerve(this, &sVisibleSwitchMapPartsNrvDisappear);
}

void UpperBlockNrvWait::execute(al::NerveKeeper* a1)
{
    UpperBlock* host = (UpperBlock*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::updateShadow(host);
    }
    s32 tailAttackTimer = host->mTailAttackTimer;
    if (tailAttackTimer > 0) host->mTailAttackTimer = tailAttackTimer - 1;
}
