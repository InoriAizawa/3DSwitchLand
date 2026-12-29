#include "Item/SuperLeafSpecial.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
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
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvOnGround.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvPopUpAbove.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvPopUpFront.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvTakeOut.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHolder.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool SuperLeafSpecial::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, (al::NerveStateBase*)mScaleState);
    rp::addItemStockSuperLeafSpecial(al::getTrans(this));
    rp::changePlayerFigureBySuperLeafSpecial(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void SuperLeafSpecial::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafSpecialNrvPopUpFront);
}

void SuperLeafSpecial::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "SuperLeafSpecial", NULL);
    al::initNerve(this, &sSuperLeafSpecialNrvWait, 5);
    mMoveParam = new ItemMoveParam();
    mScaleState = rp::createItemScaleState();
    ItemStateAppearOnSpot* appearOnSpotState = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)appearOnSpotState, &sSuperLeafSpecialNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpForward* popUpForwardState = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpForwardState, &sSuperLeafSpecialNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpAbove* popUpAboveState = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpAboveState, &sSuperLeafSpecialNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    ItemStateAppearTakeOut* takeOutState = new ItemStateAppearTakeOut(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)takeOutState, &sSuperLeafSpecialNrvTakeOut, "\216\346\202\350\217\157\202\265\217\157\214\273" /* 取り出し出現 */);
    ItemStateOnGround* onGroundState = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)onGroundState, &sSuperLeafSpecialNrvOnGround, "\220\332\222\156" /* 接地 */);
    makeActorAppeared();
}

void SuperLeafSpecial::control()
{
    rp::updateItemScaleState(this, (al::NerveStateBase*)mScaleState);
}

SuperLeafSpecial::SuperLeafSpecial(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
}

void rp::changePlayerFigureBySuperLeafSpecial(al::HitSensor* playerSensor)
{
    s32 itemType;
    itemType = 5;
    ((PlayerFigureStatus*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40))->changeByItem(itemType);
}

bool rp::tryStartDemoWithPuppet(DemoSceneObjHolder* demoObjHolder)
{
    if (!rp::isPlayerBind()) {
        PlayerPuppet* playerPuppet = ((PlayerHolder*)al::getSceneObj(cSceneObjId_PlayerHolder))->tryStartPuppet();
        if (playerPuppet) {
            playerPuppet->startAction("Wait");
            playerPuppet->hide();
            demoObjHolder->appear();
            return true;
        }
    }
    return false;
}

bool rp::addItemStockSuperLeafSpecial(const sead::Vector3f& position)
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->tryStockItem(4, position);
}

void SuperLeafSpecialNrvWait::execute(al::NerveKeeper* a1)
{
    SuperLeafSpecial* host = (SuperLeafSpecial*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
