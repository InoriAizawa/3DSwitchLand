#include "Item/BoomerangFlower.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOut.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BoomerangFlowerNrvAppearOnSpot.hpp"
#include "Library/Nerve/BoomerangFlowerNrvOnGround.hpp"
#include "Library/Nerve/BoomerangFlowerNrvPopUpAbove.hpp"
#include "Library/Nerve/BoomerangFlowerNrvPopUpFront.hpp"
#include "Library/Nerve/BoomerangFlowerNrvTakeOut.hpp"
#include "Library/Nerve/BoomerangFlowerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BoomerangFlower::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, mScaleState);
    rp::addItemStockBoomerangFlower(al::getTrans(this));
    rp::changePlayerFigureByBoomerangFlower(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void BoomerangFlower::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sBoomerangFlowerNrvPopUpFront);
}

void BoomerangFlower::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BoomerangFlower", NULL);
    al::initNerve(this, &sBoomerangFlowerNrvWait, 5);
    mScaleState = (al::NerveStateBase*)rp::createItemScaleState();
    mMoveParam = new ItemMoveParam();
    ItemStateAppearOnSpot* stateAppearOnSpot = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)stateAppearOnSpot, &sBoomerangFlowerNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpForward* statePopUpFront = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpFront, &sBoomerangFlowerNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpAbove* statePopUpAbove = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpAbove, &sBoomerangFlowerNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    ItemStateAppearTakeOut* stateTakeOut = new ItemStateAppearTakeOut(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)stateTakeOut, &sBoomerangFlowerNrvTakeOut, "\216\346\202\350\217\157\202\265\217\157\214\273" /* 取り出し出現 */);
    ItemStateOnGround* stateOnGround = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)stateOnGround, &sBoomerangFlowerNrvOnGround, "\220\332\222\156" /* 接地 */);
    makeActorAppeared();
}

void BoomerangFlower::control()
{
    rp::updateItemScaleState(this, mScaleState);
}

BoomerangFlower::BoomerangFlower(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

void BoomerangFlower::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    al::sendMsg41(other, self);
}

void rp::changePlayerFigureByBoomerangFlower(al::HitSensor* playerSensor)
{
    s32 b10;
    b10 = 4;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(b10);
}

bool rp::addItemStockBoomerangFlower(const sead::Vector3f& position)
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->tryStockItem(5, position);
}

void BoomerangFlowerNrvWait::execute(al::NerveKeeper* a1)
{
    BoomerangFlower* host = (BoomerangFlower*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
