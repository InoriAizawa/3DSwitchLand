#include "Layout/ButtonItemStockParts.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStockDirectorDraw.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ButtonItemStockNrvConfirm.hpp"
#include "Library/Nerve/ButtonItemStockNrvGet.hpp"
#include "Library/Nerve/ButtonItemStockNrvGetWait.hpp"
#include "Library/Nerve/ButtonItemStockNrvInvalid.hpp"
#include "Library/Nerve/ButtonItemStockNrvNoItem.hpp"
#include "Library/Nerve/ButtonItemStockNrvOff.hpp"
#include "Library/Nerve/ButtonItemStockNrvUse.hpp"
#include "Library/Nerve/ButtonItemStockNrvWait.hpp"
#include "Library/Nerve/ItemStockDirectorNrvConfirm.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStartWarp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerPuppetActive.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern const char* sItemStockModelNames[6];

ButtonItemStock::ButtonItemStock(const al::LayoutInitInfo& info, const al::ActorInitInfo& actorInfo)
    : al::LayoutActor("\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */)
{
    mButtonGroup = NULL;
    mItemModels = NULL;
    mCurrentItemModel = NULL;
    mIsValidInput = true;
    mIsInvalidPatapataWing = false;
    al::initLayoutActor(this, info, "ButtonItemStock", NULL);
    ButtonGroup* buttonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "ItemStock", "\203\173\203\136\203\223\201\106\203\101\203\103\203\145\203\200\216\147\227\160" /* ボタン：アイテム使用 */, 0, "ButtonItemStockButton");
    mItemModels = (al::LiveActor**)operator new[](0x18);
    for (s32 i = 0; i < 6; i++) {
        mItemModels[i] = new al::LiveActor(sItemStockModelNames[i]);
        const char* p3 = rp::getStockItemModelName((StockItem)(i + 1));
        al::initChildActorWithArchiveNameNoPlacementInfo(mItemModels[i], actorInfo, p3, "ItemStock");
        al::LiveActor* itemModels = mItemModels[i];
        itemModels->makeActorDead();
    }
    initNerve(&sButtonItemStockNrvNoItem, 0);
    StockItem v17 = rp::getStockItem();
    if (v17 == cStockItem_None) {
        al::startPaneGroupAnim(this, "ItemStock", "NoItem", 0);
    } else {
        al::LiveActor* currentItemModel = mCurrentItemModel;
        if (currentItemModel) currentItemModel->makeActorDead();
        mCurrentItemModel = mItemModels[v17 - 1];
        ButtonBase* buttonBase = rp::getButton(mButtonGroup, 0);
        buttonBase->enable();
        al::setNerve((al::LiveActor*)this, &sButtonItemStockNrvGet);
    }
    al::LayoutActor::appear();
}

bool rp::tryUseStockItem()
{
    sead::Quatf itemQuat;
    sead::Vector3f itemPos;
    sead::Quatf playerQuat;
    sead::Vector3f downOffset;
    sead::Vector3f vector2;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    al::ISceneObj* director = iSceneObj;
    s32 v2 = field<u8>(field<s32>(iSceneObj, 0xC), 0x3C);
    if (v2 != 0) {
        StockItem stockItem = rp::getStockItem();
        if (stockItem == cStockItem_PatapataWing) {
            if (rp::isPlayerBind() || rp::isPlayerBlinkFigure() || func_002D1928() != 0 || rp::isPlayerPuppetActive()) {
                v2 = 0;
                return v2;
            }
            al::setNerve((al::LiveActor*)director, &sItemStockDirectorNrvConfirm);
        } else {
            rp::setPlaySessionStockItem(cStockItem_None);
            itemPos = *&sead::Vector3f::zero;
            rp::getPlayerLookAtPos(&itemPos);
            vector2.setMul(*rp::getPlayerUp(), -50.0f);
            downOffset = vector2;
            itemPos.setAdd(itemPos, downOffset);
            f32 x24 = sead::Quatf::unit.x;
            f32 s_00430504 = flt((s32)data_00430504);
            f32 x25 = data_00430508;
            playerQuat.w = flt((s32)data_0043050C);
            playerQuat.x = x24;
            playerQuat.y = s_00430504;
            playerQuat.z = x25;
            rp::calcPlayerQuat(&playerQuat);
            al::makeQuatUpFront(&itemQuat, sead::Vector3f::ey, *rp::getPlayerFront());
            if (stockItem == cStockItem_KinokoSuper) {
                rp::takeOutItemKinokoSuper((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_FireFlower) {
                rp::takeOutItemFireFlower((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_SuperLeaf) {
                rp::takeOutItemSuperLeaf((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_SuperStar) {
                rp::takeOutItemSuperStar((al::LiveActor*)director, itemPos, itemQuat);
            } else if (stockItem == cStockItem_BoomerangFlower) {
                rp::takeOutItemBoomerangFlower((al::LiveActor*)director, itemPos, itemQuat);
            }
            al::IUseAudioKeeper* iUseAudioKeeper = (al::IUseAudioKeeper*)field<s32>(director, 0xC);
            if (iUseAudioKeeper) iUseAudioKeeper = (al::IUseAudioKeeper*)((u8*)iUseAudioKeeper + 0x4);
            al::startSeByName(iUseAudioKeeper, "SeSyItemGoOutOfStock");
        }
        return true;
    }
    return v2;
}

void rp::takeOutItemFireFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 fireFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getFireFlower(actor);
    if (fireFlower != 0) fireFlower += 0x60;
    vcall<void>(fireFlower, 0x4, (s32)&trans, (s32)&quat);
}

void rp::takeOutItemKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
    if (kinokoSuper != 0) kinokoSuper += 0x60;
    vcall<void>(kinokoSuper, 0x4, (s32)&trans, (s32)&quat);
}

void rp::takeOutItemBoomerangFlower(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 boomerangFlower = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getBoomerangFlower(actor);
    if (boomerangFlower != 0) boomerangFlower += 0x60;
    vcall<void>(boomerangFlower, 0x4, (s32)&trans, (s32)&quat);
}

void rp::takeOutItemSuperLeaf(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superLeaf = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
    if (superLeaf != 0) superLeaf += 0x60;
    vcall<void>(superLeaf, 0x4, (s32)&trans, (s32)&quat);
}

void rp::takeOutItemSuperStar(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superLeafSpecial = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
    if (superLeafSpecial != 0) superLeafSpecial += 0x60;
    vcall<void>(superLeafSpecial, 0x4, (s32)&trans, (s32)&quat);
}

void rp::calcPlayerQuat(sead::Quatf* quat)
{
    sead::Vector3f* vector3f = &((PlayerActor*)getPlayerActor())->getProperty()->mFrontVec;
    al::makeQuatUpFront(quat, ((PlayerActor*)getPlayerActor())->getProperty()->mUpVec, *vector3f);
}

sead::Vector3f* rp::getPlayerFront()
{
    return &((PlayerActor*)getPlayerActor())->getProperty()->mFrontVec;
}

s32 func_002D1928()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(field<s32>(playerActor, 0x74), 0x50);
    return vcall<s32>(v, 0x8);
}

void ButtonItemStockNrvInvalid::execute(al::NerveKeeper* a1)
{
    ButtonItemStock* host = (ButtonItemStock*)a1->mHost;
    if (al::isFirstStep(host)) {
        ButtonBase* buttonBase = rp::getButton(host->mButtonGroup, 0);
        buttonBase->release();
        rp::updateButtonGroup(host->mButtonGroup);
    }
    if (!host->mIsValidInput || rp::isInPlayerControlOffArea(rp::getPlayerTrans())) return;
    al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvWait);
}

void ButtonItemStockNrvGet::execute(al::NerveKeeper* a1)
{
    ButtonItemStock* host = (ButtonItemStock*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "ItemStock", "Get", 0);
    if (al::isStep(host, 5)) {
        al::LiveActor* currentItemModel = host->mCurrentItemModel;
        currentItemModel->makeActorAppeared();
    }
    if (!al::isPaneGroupAnimEnd(host, "ItemStock", 0)) return;
    al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvWait);
}

void ButtonItemStockNrvNoItem::execute(al::NerveKeeper* a1)
{

}

void ButtonItemStockNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonItemStock* host = (ButtonItemStock*)a1->mHost;
    if (!host->mIsValidInput || rp::isInPlayerControlOffArea(rp::getPlayerTrans())) {
        al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvInvalid);
        return;
    }
    StockItem stockItem = rp::getStockItem();
    bool isInvalidPatapataWing = host->mIsInvalidPatapataWing;
    s32 isPatapataWing = stockItem == cStockItem_PatapataWing ? 1 : 0;
    if (isInvalidPatapataWing && isPatapataWing != 0) {
        al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvOff);
        return;
    }
    bool v4 = al::isFirstStep(host);
    if (v4) al::tryStartAction(host->mCurrentItemModel, "Stock");
    rp::updateButtonGroup(host->mButtonGroup);
    ButtonBase* button = rp::getButton(host->mButtonGroup, 0);
    bool v10 = ((ButtonBase_14&)*button).isDecided();
    if (!v10) return;
    bool v12 = rp::tryUseStockItem();
    if (!v12) {
        ButtonBase* releasedButton = rp::getButton(host->mButtonGroup, 0);
        releasedButton->release();
        al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvWait);
        return;
    }
    if (isPatapataWing == 0) {
        al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvUse);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvConfirm);
}

void ButtonItemStockNrvUse::execute(al::NerveKeeper* a1)
{
    ButtonItemStock* host = (ButtonItemStock*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::LiveActor* currentItemModel = host->mCurrentItemModel;
        currentItemModel->makeActorDead();
    }
    rp::updateButtonGroup(host->mButtonGroup);
    ButtonBase* buttonBase = rp::getButton(host->mButtonGroup, 0);
    if (!((ButtonBase_14&)*buttonBase).isReleased()) return;
    ButtonBase* buttonBase2 = rp::getButton(host->mButtonGroup, 0);
    buttonBase2->release();
    al::startPaneGroupAnim(host, "ItemStock", "NoItem", 0);
    al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvNoItem);
}

void ButtonItemStockNrvConfirm::execute(al::NerveKeeper* a1)
{

}

void ButtonItemStockNrvGetWait::execute(al::NerveKeeper* a1)
{

}

void ButtonItemStockNrvOff::execute(al::NerveKeeper* a1)
{
    ButtonItemStock* host = (ButtonItemStock*)a1->mHost;
    if (al::isFirstStep(host)) {
        ButtonBase* buttonBase = rp::getButton(host->mButtonGroup, 0);
        buttonBase->disable();
        al::tryStartAction(host->mCurrentItemModel, "Off");
    }
    if (host->mIsInvalidPatapataWing) return;
    ButtonBase* buttonBase2 = rp::getButton(host->mButtonGroup, 0);
    buttonBase2->enable();
    al::setNerve((al::LiveActor*)host, &sButtonItemStockNrvWait);
}
