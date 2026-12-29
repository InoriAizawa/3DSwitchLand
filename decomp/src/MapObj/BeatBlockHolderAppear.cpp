#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/BeatBlock.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/BeatBlockHolder.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The groups appear one after the other, then all go.
void BeatBlockHolder::exeAppear()
{
    s32 v = mTimer + 1;
    mTimer = v;
    if (!mIsSyncBgm) {
        if (v < mInterval) return;
    } else if (!rp::isBgmBeat(mOrder + 2)) {
        return;
    }
    s32 orderMax = mOrderMax;
    s32 v3 = mOrder + 1;
    mOrder = v3;
    mTimer = 0;
    if (v3 > orderMax) {
        mOrder = -1;
        al::LiveActorGroup* blocks2 = mBlocks;
        if (blocks2) {
            s32 actorNum2 = blocks2->mActorNum;
            for (s32 j = 0; actorNum2 > j; j++) {
                ((BeatBlock*)mBlocks->mActors[j])->startDisappear();
            }
        }
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatBlockTrgMain");
        return;
    }
    al::LiveActorGroup* blocks = mBlocks;
    if (blocks) {
        s32 actorNum = blocks->mActorNum;
        for (s32 i = 0; i < actorNum; i++) {
            al::LiveActor* actors = mBlocks->mActors[i];
            if (field<s32>(actors, 0x60) == v3) ((BeatBlock*)actors)->startAppear();
        }
    }
    al::Se* se = al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatBlockTrgSub");
    al::setSeParam(se, 0, (s16)mOrder);
    return;
}
