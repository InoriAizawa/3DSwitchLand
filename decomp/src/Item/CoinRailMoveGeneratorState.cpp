#include "Item/CoinRailMoveGenerator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool CoinRailMoveGenerator::isGot()
{
    s32 isAllGot;
    for (s32 i = 0; mCoinGroup->mActorNum > i; i++) {
        al::LiveActor* coin = mCoinGroup->mActors[i];
        isAllGot = vcall<s32>(coin, 0x60);
        if (isAllGot == 0) return isAllGot;
    }
    isAllGot = 1;
    return isAllGot;
}
