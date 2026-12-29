#include "Item/FireFlower.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/FireFlowerAppear.hpp"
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
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FireFlowerNrvAppearOnSpot.hpp"
#include "Library/Nerve/FireFlowerNrvOnGround.hpp"
#include "Library/Nerve/FireFlowerNrvPopUpAbove.hpp"
#include "Library/Nerve/FireFlowerNrvPopUpFront.hpp"
#include "Library/Nerve/FireFlowerNrvTakeOut.hpp"
#include "Library/Nerve/FireFlowerNrvWait.hpp"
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
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool FireFlower::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, mScaleState);
    rp::addItemStockFireFlower(al::getTrans(this));
    rp::changePlayerFigureByFireFlower(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void FireFlower::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sFireFlowerNrvPopUpFront);
}

void FireFlower::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "FireFlower", NULL);
    al::initNerve(this, &sFireFlowerNrvWait, 5);
    mMoveParam = new ItemMoveParam();
    mScaleState = (al::NerveStateBase*)rp::createItemScaleState();
    ItemStateAppearOnSpot* appearOnSpotState = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)appearOnSpotState, &sFireFlowerNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpForward* popUpFrontState = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpFrontState, &sFireFlowerNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpAbove* popUpAboveState = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpAboveState, &sFireFlowerNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    ItemStateAppearTakeOut* takeOutState = new ItemStateAppearTakeOut(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)takeOutState, &sFireFlowerNrvTakeOut, "\216\346\202\350\217\157\202\265\217\157\214\273" /* 取り出し出現 */);
    ItemStateOnGround* onGroundState = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)onGroundState, &sFireFlowerNrvOnGround, "\220\332\222\156" /* 接地 */);
    makeActorAppeared();
}

void FireFlower::control()
{
    rp::updateItemScaleState(this, mScaleState);
}

FireFlower::FireFlower(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

void rp::changePlayerFigureByFireFlower(al::HitSensor* playerSensor)
{
    s32 item;
    item = 2;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(item);
}

bool rp::addItemStockFireFlower(const sead::Vector3f& position)
{
    al::ISceneObj* stockDirector = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!stockDirector || (u32)(s32)stockDirector == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)stockDirector + -0x8))->tryStockItem(2, position);
}

void FireFlowerNrvWait::execute(al::NerveKeeper* a1)
{
    FireFlower* host = (FireFlower*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
