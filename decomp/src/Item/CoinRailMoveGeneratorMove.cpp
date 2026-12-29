#include "Enemy/Kameck.hpp"
#include "Item/CoinRailMoveGenerator.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/Rope.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CoinRailMoveGenerator::exeMove()
{
    al::LiveActor* nextTopCoin;
    s32 i = 0;
    if (mCoinGroup->mActorNum > 0) {
        while (mCoinGroup->mActors[i]->mFlags.mIsDead) {
            i++;
            if (mCoinGroup->mActorNum <= i) goto L81;
        }
        for (s32 coinIndex = 0; mCoinGroup->mActorNum > coinIndex; coinIndex++) {
            al::LiveActor* actors = mCoinGroup->mActors[coinIndex];
            if (!actors->mFlags.mIsDead) {
                al::moveRail(actors, mMoveSpeed);
                al::syncRailTrans(actors);
                s32 pointNo = al::getRailPointNo(actors);
                if (pointNo != mRailPointNos[coinIndex] && al::getRailPointArg0(actors, al::getRailPointNo(actors)) == 1) {
                    al::emitEffect(actors ? &((al::IUseEffectKeeper&)*actors) : NULL, "WaterInOut", NULL);
                    al::startSeByName(actors ? &((al::IUseAudioKeeper&)*actors) : NULL, "SeOjCoinWaterAppear");
                }
                mRailPointNos[coinIndex] = al::getRailPointNo(actors);
            } else {
                al::LiveActor* topCoin = mTopCoin;
                if (topCoin == actors) {
                    bool isTopReachedEdge = al::isRailReachedEdge(topCoin);
                    al::LiveActor* topCoin2 = mTopCoin;
                    if (!isTopReachedEdge) {
                        bool isLoop = al::isLoopRail(topCoin2);
                        s32 j = 0;
                        s32 actorNum = mCoinGroup->mActorNum;
                        if (!isLoop) {
                            if (actorNum > 0) {
                                do {
                                    s32* p = &mCoinGroup->mActorNum;
                                    nextTopCoin = (al::LiveActor*)field<s32>(p[1], *p * 4 - j * 4 - 0x4);
                                    if (!nextTopCoin->mFlags.mIsDead) goto L7E;
                                    j++;
                                } while (mCoinGroup->mActorNum > j);
                            }
                        } else if (actorNum > 0) {
                            do {
                                nextTopCoin = mCoinGroup->mActors[j];
                                if (!nextTopCoin->mFlags.mIsDead) goto L7E;
                                j++;
                            } while (mCoinGroup->mActorNum > j);
                        }
                    } else {
                        bool isLoop2 = al::isLoopRail(topCoin2);
                        s32 k = 0;
                        s32 actorNum2 = mCoinGroup->mActorNum;
                        if (!isLoop2) {
                            if (actorNum2 > 0) {
                                do {
                                    nextTopCoin = mCoinGroup->mActors[k];
                                    if (!nextTopCoin->mFlags.mIsDead) goto L7E;
                                    k++;
                                } while (mCoinGroup->mActorNum > k);
                            }
                        } else if (actorNum2 > 0) {
                            do {
                                s32* p2 = &mCoinGroup->mActorNum;
                                nextTopCoin = (al::LiveActor*)field<s32>(p2[1], *p2 * 4 - k * 4 - 0x4);
                                if (!nextTopCoin->mFlags.mIsDead) goto L7E;
                                k++;
                            } while (mCoinGroup->mActorNum > k);
                        }
                    }
                    nextTopCoin = NULL;
                L7E:;
                    mTopCoin = nextTopCoin;
                    if (!nextTopCoin) goto L81;
                }
            }
        }
        bool isReachedEdge = al::isRailReachedEdge(mTopCoin);
        if (isReachedEdge) {
            mTopCoin = findTopCoin();
            for (s32 m = 0; mCoinGroup->mActorNum > m; m++) {
                al::reverseRail(mCoinGroup->mActors[m]);
            }
        }
        return;
    }
L81:;
    kill();
}
