#include "Item/CoinGathering.hpp"

#include "Item/Coin.hpp"
#include "Item/CoinRailMoveGenerator.hpp"
#include "Item/CoinRing.hpp"
#include "Item/IUseItemGathering.hpp"
#include "Item/ItemGathering.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

IUseItemGathering* CoinGathering::createItem(const al::ActorInitInfo& info, s32 index)
{
    void* item;
    const char* objectName = al::getLinksActorObjectName(info, index);
    const char* p2 = objectName;
    if (p2) {
        if (!al::isEqualString(objectName, "Coin")) {
            if (!al::isEqualString(p2, "CoinRailMove")) {
                objectName = (const char*)al::isEqualString(p2, "CoinRing");
                if (!objectName) return (IUseItemGathering*)objectName;
                CoinRing* coinRing_ = new CoinRing("CoinRing");
                item = coinRing_;
                ((void (*)(s32, s32))field<s32>(field<s32>(coinRing_, 0x0), 0x60))((s32)item, (s32)this);
                al::initLinksActor((al::LiveActor*)item, info, index);
                if (!item) return NULL;
            } else {
                CoinRailMoveGenerator* coinRailMove = new CoinRailMoveGenerator("\203\122\203\103\203\223[\203\214\201\133\203\213\210\332\223\256]" /* コイン[レール移動] */);
                item = coinRailMove;
                ((void (*)(s32, s32))field<s32>(field<s32>(coinRailMove, 0x0), 0x68))((s32)item, (s32)this);
                al::initLinksActor((al::LiveActor*)item, info, index);
                if (!item) return NULL;
            }
        } else {
            item = new Coin("\203\122\203\103\203\223[\203\122\203\214\203\116\203\126\203\207\203\223]" /* コイン[コレクション] */);
            vcall<void>(item, 0x68, (s32)this);
            al::initLinksActor((al::LiveActor*)item, info, index);
            if (!item) return NULL;
        }
        objectName = (const char*)((u8*)item + 0x60);
        return (IUseItemGathering*)objectName;
    }
    return (IUseItemGathering*)objectName;
}

void CoinGathering::onComplete()
{
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRailCoinComplete");
}

void CoinGathering::onGetItem()
{

}

void CoinGathering::onFail()
{

}

CoinGathering::CoinGathering(const char* name)
    : ItemGathering(name)
{
    al::initActorSeKeeper(this, sead::SafeString("CoinGathering"), 4);
}
