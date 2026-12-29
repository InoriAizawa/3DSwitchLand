#include "MapObj/Picket.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/PicketNrvPush.hpp"
#include "Library/Nerve/PicketNrvPushInvincible.hpp"
#include "Library/Nerve/PicketNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/PicketItem.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void al::setShadowTransPtr(al::LiveActor* actor, sead::Vector3f* transPtr, s32 index)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    al::ShadowMask** shadows = shadowKeeper->mShadows;
    if ((u32)shadowKeeper->mShadowNum > (u32)index) {
        s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
        s32 v = shadowKeeper->mFirstIndex + index;
        if (maxShadowNum <= v) v -= maxShadowNum;
        shadows = &shadows[v];
    }
    al::ShadowMask* shadows2 = *shadows;
    shadows2->mBaseMtx = NULL;
    shadows2->mTransPtr = transPtr;
}

bool Picket::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgHipDrop5Or8(msg) || !al::isNerve(this, &sPicketNrvWait) || mPushNum >= 2) return false;
    al::setNerve(this, &sPicketNrvPush);
    if (!rp::isPlayerInvincible()) {
        al::setNerve(this, &sPicketNrvPush);
    } else {
        al::setNerve(this, &sPicketNrvPushInvincible);
    }
    return true;
}

void Picket::initAfterPlacement()
{
    sead::Vector3f trans;
    sead::Vector3f* transPtr = &al::getTrans(this);
    f32 x = transPtr->x;
    f32 y = transPtr->y;
    trans.z = transPtr->z;
    trans.x = x;
    trans.y = y;
    trans.y = y - (f32)mPushNum * 70.0f;
    al::setTrans(this, trans);
}

void Picket::init(const al::ActorInitInfo& info)
{
    s32 objectName[4];
    s32 item;
    al::initActorWithArchiveName(this, info, "Picket", NULL);
    al::tryGetObjectName((const char**)objectName, info);
    if (al::isEqualString((const char*)field<s32>(objectName, 0x0), "Picket")) {
        mItem = cPicketItem_None;
    } else if (!al::isEqualString((const char*)field<s32>(objectName, 0x0), "PicketCoin")) {
        if (!al::isEqualString((const char*)field<s32>(objectName, 0x0), "PicketCoin3")) {
            if (!al::isEqualString((const char*)field<s32>(objectName, 0x0), "PicketSuperLeaf")) goto L3B;
            rp::initItemSuperLeafAndKinokoSuper(this, info);
            item = 2;
        } else {
            rp::initItemPopCoin(this, info, 3);
            item = 1;
        }
        mItem = (PicketItem)item;
    } else {
        rp::initItemPopCoin(this, info, 1);
        mItem = cPicketItem_Coin;
    }
L3B:;
    al::tryGetArg0(&mPushNum, info);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::setShadowTransPtr(this, &mInitTrans, 0);
    al::initNerve(this, &sPicketNrvWait, 0);
    makeActorAppeared();
}

Picket::Picket(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mItem = cPicketItem_None;
    mPushNum = 0;
    mInitTrans = *&sead::Vector3f::zero;
}

void PicketNrvWait::execute(al::NerveKeeper* a1)
{

}

void PicketNrvPush::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans;
    Picket* host = (Picket*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* transPtr = &al::getTrans(host);
        f32 x5 = transPtr->x;
        f32 y = transPtr->y;
        trans.z = transPtr->z;
        trans.x = x5;
        trans.y = y;
        trans.y = y - 70.0f;
        al::setTrans(host, trans);
        s32 pushNum = host->mPushNum + 1;
        host->mPushNum = pushNum;
        if (pushNum == 2) host->appearItem();
        al::startHitReaction(host, "\211\237\202\265\215\236\202\335" /* 押し込み */);
    }
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::setNerve(host, &sPicketNrvWait);
}

void PicketNrvPushInvincible::execute(al::NerveKeeper* a1)
{
    sead::Vector3f trans2;
    sead::Vector3f trans;
    f32 y;
    Picket* host = (Picket*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* transPtr = &al::getTrans(host);
        f32 x5 = transPtr->x;
        y = transPtr->y;
        trans.z = transPtr->z;
        trans.x = x5;
        trans.y = y;
        trans.y = y - 70.0f;
        al::setTrans(host, trans);
        host->mPushNum++;
        al::startHitReaction(host, "\211\237\202\265\215\236\202\335" /* 押し込み */);
    }
    if (al::isStep(host, 1)) {
        host->appearItem();
        if (host->mPushNum < 2) {
            sead::Vector3f* transPtr2 = &al::getTrans(host);
            f32 x18 = transPtr2->x;
            f32 y2 = transPtr2->y;
            trans2.z = transPtr2->z;
            trans2.x = x18;
            trans2.y = y2;
            trans2.y = y2 - 70.0f;
            al::setTrans(host, trans2);
            host->mPushNum++;
        }
    }
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::setNerve(host, &sPicketNrvWait);
}
