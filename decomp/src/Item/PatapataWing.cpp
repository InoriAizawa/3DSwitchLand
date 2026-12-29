#include "Item/PatapataWing.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/PatapataWingAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingNrvAppear.hpp"
#include "Library/Nerve/PatapataWingNrvGot.hpp"
#include "Library/Nerve/PatapataWingNrvPlaced.hpp"
#include "Library/Nerve/PatapataWingNrvPopUpAbove.hpp"
#include "Library/Nerve/PatapataWingNrvPopUpFront.hpp"
#include "Library/Nerve/PatapataWingNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool PatapataWing::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isReceived;
    if (al::isNerve(this, &sPatapataWingNrvGot)) {
        isReceived = 0;
    } else {
        if (!rp::isMsgItemGet(msg)) return rp::receiveMsgItemCommon(msg, other, self, this, mScaleState);
        al::startHitReactionGet(this);
        s32 isPopUp = al::isNerve(this, &sPatapataWingNrvPlaced) ^ 1;
        rp::stockPatapataWing(al::getTrans(this), isPopUp);
        al::hideModel(this);
        al::setNerve(this, &sPatapataWingNrvGot);
        isReceived = 1;
    }
    return isReceived;
}

void PatapataWing::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sPatapataWingNrvPopUpFront);
}

void PatapataWing::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PatapataWing", NULL);
    mScaleState = (al::NerveStateBase*)rp::createItemScaleState();
    rp::useMessageWindow();
    al::initNerve(this, &sPatapataWingNrvPlaced, 5);
    mMoveParam = new ItemMoveParam();
    ItemStateAppearPopUpAbove* statePopUpAbove = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpAbove, &sPatapataWingNrvPopUpAbove, "PopUpAbove");
    ItemStateAppearPopUpForward* statePopUpFront = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpFront, &sPatapataWingNrvPopUpFront, "PopUpFront");
    ItemStateAppearOnSpot* stateAppear = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)stateAppear, &sPatapataWingNrvAppear, "Appear");
    ItemStateOnGround* stateOnGround = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)stateOnGround, &sPatapataWingNrvWait, "Wait");
    makeActorAppeared();
}

void PatapataWing::appear()
{
    al::LiveActor::appear();
    if (mFlags.mIsHideModel) al::showModel(this);
    al::setNerve(this, &sPatapataWingNrvWait);
}

void PatapataWing::control()
{
    rp::updateItemScaleState(this, mScaleState);
}

PatapataWing::PatapataWing(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

bool ItemStockDirector::tryStockPatapataWing(const sead::Vector3f& trans, bool isPopUp)
{
    startStock(6, trans, isPopUp);
    return true;
}

bool rp::stockPatapataWing(const sead::Vector3f& trans, bool isPopUp)
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->tryStockPatapataWing(trans, isPopUp);
}

void PatapataWingNrvGot::execute(al::NerveKeeper* a1)
{
    PatapataWing* host = (PatapataWing*)a1->mHost;
    if (!al::isStep(host, 0xF)) return;
    host->kill();
}

void PatapataWingNrvPlaced::execute(al::NerveKeeper* a1)
{
    PatapataWing* host = (PatapataWing*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void PatapataWingNrvWait::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((PatapataWing*)a1->mHost);
}
