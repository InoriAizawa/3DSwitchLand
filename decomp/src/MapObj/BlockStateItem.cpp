#include "MapObj/BlockStateItem.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemType.hpp"
#include "Layout/WindowConfirmStart.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/BlockStateItemNrvCoin10.hpp"
#include "Library/Nerve/BlockStateItemNrvCoinRandom10.hpp"
#include "Library/Nerve/BlockStateItemNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockEmpty.hpp"
#include "MapObj/BlockStateCoin10.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"
#include "MapObj/BlockStateItemReceiveMsg.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/SnowCover.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003C0F00[];

void BlockStateItem::init()
{
    al::FunctorBase functorBase;
    ItemType itemType = mItemType;
    if (itemType != cItemType_Coin10 && itemType != cItemType_CoinInfinity) {
        if (itemType != cItemType_CoinRandom10) {
            initNerve(&sBlockStateItemNrvWait, 1);
            return;
        }
        initNerve(&sBlockStateItemNrvCoinRandom10, 1);
        BlockStateCoinRandom10* stateCoinRandom10 = new BlockStateCoinRandom10(mActor);
        mStateCoinRandom10 = stateCoinRandom10;
        al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateCoinRandom10, &sBlockStateItemNrvCoinRandom10, "CoinRandom10");
        return;
    }
    initNerve(&sBlockStateItemNrvCoin10, 1);
    BlockStateCoin10* stateCoin10 = new BlockStateCoin10(mActor);
    mStateCoin10 = stateCoin10;
    al::initNerveState((al::IUseNerve*)this, (al::NerveStateBase*)stateCoin10, &sBlockStateItemNrvCoin10, "Coin10");
    copy<2>(&functorBase.mFunction, (void*)data_003C0F00);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5BBC;
    functorBase.mObject = this;
    mStateCoin10->setAppearFunctor(functorBase);
    if (mItemType == cItemType_CoinInfinity) mStateCoin10->mMaxCoinNum = -1;
}

void BlockStateCoin10::setAppearFunctor(const al::FunctorBase& functor)
{
    mAppearFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}

BlockStateItem::BlockStateItem(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& name, bool isUseBlockEmpty, bool isIgnoreClippingTrans)
{
    s32 partsName2[2];
    s32 longName[2];
    s32 emptyName[2];
    s32 transparentName[2];
    s32 partsName[2];
    s32 isSnowCover[1];
    mActor = actor;
    mBlockEmpty = NULL;
    mItemType = cItemType_Coin;
    mPropellerBlock = NULL;
    mAppearFunctor = NULL;
    mStateCoin10 = NULL;
    mStateCoinRandom10 = NULL;
    mIsHitByRolling = false;
    mAppearDir = -1;
    mIsAppearForward = false;
    mAppearSeName = NULL;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
    mSnowCover = NULL;
    mItemType = rp::initItemByObjectName(actor, info, name.cstr());
    bool isAppearForward = al::tryGetArg7(&mAppearDir, info);
    if (isAppearForward) mIsAppearForward = true;
    al::tryGetArg6(&mAppearDir, info);
    rp::initShadowByArg4AndArg5(actor, info, !isIgnoreClippingTrans ? &mClippingTrans : NULL);
    if (mItemType == cItemType_Propeller) {
        void* propeller = operator new(0x7C);
        if (propeller) {
            new (((sead::SafeString*)partsName)) sead::SafeString("\203\166\203\215\203\171\203\211\203\165\203\215\203\142\203\116" /* プロペラブロック */);
            new (propeller) PropellerBlock((*(sead::SafeString*)partsName));
        }
        mPropellerBlock = (PropellerBlock*)propeller;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)propeller, info);
        rp::initShadowByArg4AndArg5(mPropellerBlock, info, NULL);
    } else if (isUseBlockEmpty) {
        void* p2 = operator new(0x70);
        if (p2) {
            new (((sead::SafeString*)emptyName)) sead::SafeString("\213\363\203\165\203\215\203\142\203\116" /* 空ブロック */);
            new (p2) BlockEmpty((*(sead::SafeString*)emptyName));
        }
        mBlockEmpty = (BlockEmpty*)p2;
        al::initCreateActorWithPlacementInfo((al::LiveActor*)p2, info);
        if (!actor->mFlags.mIsHideShadow) {
            sead::Vector3f* vector3f = al::getShadowSize(actor, 0);
            al::setShadowSize(mBlockEmpty, *vector3f, 0);
        } else {
            al::hideShadow(mBlockEmpty);
        }
        bool isNearZeroTrans = al::isNearZero(mClippingTrans, 0.001f);
        if ((isNearZeroTrans & ~isIgnoreClippingTrans) == 0) {
            f32 clippingRadius = al::getClippingRadius(actor);
            al::setClippingInfo(mBlockEmpty, !isIgnoreClippingTrans ? &mClippingTrans : NULL, clippingRadius);
        }
        BlockEmpty* blockEmpty7 = mBlockEmpty;
        blockEmpty7->makeActorDead();
    }
    new (((sead::SafeString*)transparentName)) sead::SafeString("BlockTransparent");
    bool isTransparent = al::isEqualString(name, (*(sead::SafeString*)transparentName));
    if ((isTransparent ^ 1) != 0) {
        field<u8>(isSnowCover, 0x0) = 0;
        al::tryGetArg3((bool*)isSnowCover, info);
        if (field<u8>(isSnowCover, 0x0) != 0) {
            al::initSubActorKeeperNoFile(mActor, info, 1);
            new (((sead::SafeString*)longName)) sead::SafeString("BlockQuestionLong");
            bool isLong = al::isEqualString(name, (*(sead::SafeString*)longName));
            const char* snowCoverName = !isLong ? "SnowCoverBlock" : "SnowCoverBlockLong";
            void* cover = operator new(0x88);
            if (cover) {
                new (((sead::SafeString*)partsName2)) sead::SafeString(snowCoverName);
                new (cover) SnowCover((*(sead::SafeString*)partsName2));
            }
            mSnowCover = (SnowCover*)cover;
            al::LiveActor* actor2 = mActor;
            sead::Matrix34f* baseMtx = actor2->getBaseMtx();
            mSnowCover->initPartsModel(mActor, info, snowCoverName, baseMtx);
            al::registerSubActorSyncClipping(mActor, mSnowCover);
        }
    }
    mAppearSeName = rp::getItemAppearSeName(mItemType, 1);
}
