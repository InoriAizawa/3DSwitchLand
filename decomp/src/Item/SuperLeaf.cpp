#include "Item/SuperLeaf.hpp"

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
#include "Item/ItemStateFallLeaf.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperLeafNrvFallLeaf.hpp"
#include "Library/Nerve/SuperLeafNrvOnGround.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpAbove.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpFront.hpp"
#include "Library/Nerve/SuperLeafNrvTakeOut.hpp"
#include "Library/Nerve/SuperLeafNrvWait.hpp"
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

SuperLeaf::SuperLeaf(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

void rp::changePlayerFigureBySuperLeaf(al::HitSensor* playerSensor)
{
    s32 figure;
    figure = 3;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(figure);
}

bool rp::addItemStockSuperLeaf(const sead::Vector3f& position)
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->tryStockItem(3, position);
}

bool SuperLeaf::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, mScaleState);
    rp::addItemStockSuperLeaf(al::getTrans(this));
    rp::changePlayerFigureBySuperLeaf(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void SuperLeaf::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafNrvPopUpFront);
}

void SuperLeaf::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "SuperLeaf", NULL);
    al::initNerve(this, &sSuperLeafNrvWait, 6);
    mMoveParam = new ItemMoveParam();
    mScaleState = (al::NerveStateBase*)rp::createItemScaleState();
    ItemStateAppearOnSpot* onSpotState = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)onSpotState, &sSuperLeafNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpForward* popUpForwardState = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpForwardState, &sSuperLeafNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpAbove* popUpAboveState = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpAboveState, &sSuperLeafNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    ItemStateAppearTakeOut* takeOutState = new ItemStateAppearTakeOut(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)takeOutState, &sSuperLeafNrvTakeOut, "\216\346\202\350\217\157\202\265\217\157\214\273" /* 取り出し出現 */);
    ItemStateFallLeaf* fallLeafState = new ItemStateFallLeaf(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)fallLeafState, &sSuperLeafNrvFallLeaf, "\202\261\202\314\202\315" /* このは */);
    ItemStateOnGround* onGroundState = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)onGroundState, &sSuperLeafNrvOnGround, "\220\332\222\156" /* 接地 */);
    makeActorAppeared();
}

void SuperLeaf::control()
{
    rp::updateItemScaleState(this, mScaleState);
}

void SuperLeafNrvWait::execute(al::NerveKeeper* a1)
{
    SuperLeaf* host = (SuperLeaf*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
