#include "Item/CoinRailGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinRailGeneratorNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CoinRailGenerator::onGetCoin()
{
    s32 i = 0;
    for (;;) {
        al::LiveActorGroup* coinGroup = mCoinGroup;
        if (coinGroup->mActorNum <= i) break;
        al::LiveActor* coin = coinGroup->mActors[i];
        if (vcall<s32>(coin, 0x70) == 0) return;
        i++;
    }
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyRailCoinComplete");
    al::setNerve(this, &sCoinRailGeneratorNrvEnd);
}
