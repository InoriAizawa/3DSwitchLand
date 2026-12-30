#include "Item/AssistItem.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateFallLeaf.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/ItemStateScale.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Item/StockItem.hpp"
#include "Layout/PaneCollectCoin.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/AssistItemNrvAppear.hpp"
#include "Library/Nerve/AssistItemNrvLeaf.hpp"
#include "Library/Nerve/AssistItemNrvPopUpAbove.hpp"
#include "Library/Nerve/AssistItemNrvPopUpFront.hpp"
#include "Library/Nerve/AssistItemNrvWait.hpp"
#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerFigureRaccoonDog.hpp"
#include "Player/PlayerFireCheck.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Sequence/PlaySessionPowerUp.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/StringFind.hpp"

bool AssistItem::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, (al::NerveStateBase*)mScaleState);
    rp::tryStockPlayerItem(al::getTrans(this));
    rp::changePlayerInvincible(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void AssistItem::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sAssistItemNrvPopUpFront);
}

void AssistItem::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "AssistItem", NULL);
    mScaleState = rp::createItemScaleState();
    al::initNerve(this, &sAssistItemNrvWait, 5);
    mMoveParam = new ItemMoveParam();
    ItemStateAppearPopUpAbove* popUpAbove = new ItemStateAppearPopUpAbove(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpAbove, &sAssistItemNrvPopUpAbove, "PopUpAbove");
    ItemStateAppearPopUpForward* popUpForward = new ItemStateAppearPopUpForward(this, mMoveParam, true, false);
    al::initNerveState(this, (al::NerveStateBase*)popUpForward, &sAssistItemNrvPopUpFront, "PopUpFront");
    ItemStateAppearOnSpot* onSpot = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)onSpot, &sAssistItemNrvAppear, "Appear");
    ItemStateFallLeaf* fallLeaf = new ItemStateFallLeaf(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)fallLeaf, &sAssistItemNrvLeaf, "Leaf");
    ItemStateOnGround* onGround = new ItemStateOnGround(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)onGround, &sAssistItemNrvWait, "Wait");
    makeActorAppeared();
}

void AssistItem::appear()
{
    al::LiveActor::appear();
    al::setNerve(this, &sAssistItemNrvWait);
}

AssistItem::AssistItem(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

// Keeps what is in the stock when that is worth more, and gives ten coins instead.
bool ItemStockDirector::tryStockPlayerItem(const sead::Vector3f& trans)
{
    s32 newItem;
    bool v = rp::isPlayerFire();
    if (v) {
        newItem = 2;
    } else {
        bool v3 = rp::isPlayerFigureRaccoonDog();
        if (v3) {
            newItem = 3;
        } else {
            bool v4 = rp::isPlayerFigureRaccoonDogSpecial();
            if (v4) {
                newItem = 4;
            } else {
                bool v5 = rp::isPlayerBoomerang();
                if (!v5) return v5;
                newItem = 5;
            }
        }
    }
    StockItem oldItem = rp::getStockItem();
    s32 oldPriority = oldItem == (StockItem)7 ? 0x64 : data_003EFAB4[oldItem];
    s32 newPriority = newItem != 7 ? data_003EFAB4[newItem] : 0x64;
    if (oldPriority <= newPriority) {
        startStock(newItem, trans, false);
        return true;
    }
    al::IUseAudioKeeper* button = (al::IUseAudioKeeper*)(void*)mButton;
    if (button) button = (al::IUseAudioKeeper*)((u8*)button + 0x4);
    al::startSeByName(button, "SeSyItemStockGotCoin");
    mCoinCharger->start(trans, 0xA, false);
    return false;
}

void AssistItem::control()
{
    rp::updateItemScaleState(this, (al::NerveStateBase*)mScaleState);
}

void rp::changePlayerInvincible(al::HitSensor* player)
{
    s32 param;
    rp::invalidateStageElapsedTime();
    param = 6;
    ((PlayerFigureStatus*)field<s32>(field<s32>(player->mParentActor, 0x74), 0x40))->changeByItem(param);
}

bool rp::tryStockPlayerItem(const sead::Vector3f& trans)
{
    al::ISceneObj* stockSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!stockSceneObj || (u32)(s32)stockSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)stockSceneObj + -0x8))->tryStockPlayerItem(trans);
}

void AssistItemNrvWait::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((AssistItem*)a1->mHost);
}
