#include "Library/Nerve/ItemStockDirectorNrvStartWarp.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/Spotlight.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonItemStockNrvUse.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/ItemStockDirectorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void ButtonItemStock::startUse()
{
    al::setNerve((al::LiveActor*)this, &sButtonItemStockNrvUse);
}

void rp::startPatapataWingWarp(PlayerPuppet* puppet)
{
    rp::hideSpotLight();
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    ((PatapataWingWarper*)(void*)iSceneObj)->start(puppet);
}

void rp::hideSpotLight()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    if (!commonLayoutHolder->mSpotLight) return;
    CommonLayoutHolder* commonLayoutHolder2 = rp::getCommonLayoutHolder();
    commonLayoutHolder2->mSpotLight->hide();
}

void ItemStockDirectorNrvStartWarp::execute(al::NerveKeeper* a1)
{
    ItemStockDirector* host = (ItemStockDirector*)a1->mHost;
    if (!rp::tryStartPuppet(&host->mPuppet)) return;
    host->mButton->startUse();
    host->mWipeUpper->startOpen(-1);
    rp::startPatapataWingWarp(host->mPuppet);
    rp::setPlaySessionStockItem(cStockItem_None);
    host->mConfirmWindow = NULL;
    al::setNerve((al::LiveActor*)host, &sItemStockDirectorNrvWait);
}
