#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/BeatBlock.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/BeatBlockHolder.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// One group of blocks is there at a time.
void BeatBlockHolder::exeSwitch()
{
    if (al::isFirstStep(this)) {
        al::LiveActorGroup* blocks = mBlocks;
        s32 order = mOrder;
        if (blocks) {
            s32 actorNum = blocks->mActorNum;
            for (s32 i = 0; i < actorNum; i++) {
                al::LiveActor* actors = mBlocks->mActors[i];
                if (field<s32>(actors, 0x60) == order) ((BeatBlock*)actors)->startAppear();
            }
        }
    }
    s32 nextTimer = mTimer + 1;
    mTimer = nextTimer;
    if (!mIsSyncBgm) {
        if (nextTimer < mInterval) return;
    } else if (!rp::isBgmBeat(mOrder + 2)) {
        return;
    }
    s32 orderMax = mOrderMax;
    s32 nextOrder = mOrder + 1;
    mOrder = nextOrder;
    mTimer = 0;
    if (nextOrder > orderMax) mOrder = 0;
    s32 j = 0;
    if (orderMax >= 0) {
        do {
            s32 order2 = mOrder;
            al::LiveActorGroup* blocks2 = mBlocks;
            if (order2 != j) {
                if (blocks2) {
                    s32 actorNum2 = blocks2->mActorNum;
                    for (s32 k = 0; k < actorNum2; k++) {
                        al::LiveActor* actors2 = mBlocks->mActors[k];
                        if (field<s32>(actors2, 0x60) == j) ((BeatBlock*)actors2)->startDisappear();
                    }
                }
            } else if (blocks2) {
                s32 actorNum3 = blocks2->mActorNum;
                for (s32 m = 0; m < actorNum3; m++) {
                    al::LiveActor* actors3 = mBlocks->mActors[m];
                    if (field<s32>(actors3, 0x60) == order2) ((BeatBlock*)actors3)->startAppear();
                }
            }
            j++;
        } while (j <= mOrderMax);
    }
    if (!rp::isPlayingStarBgm()) {
        f32 x17 = (f32)mInterval;
        s32 nextBeat = mBeat + 1;
        mBeat = nextBeat;
        if (nextBeat >= 6) mBeat = 0;
        f32 x18 = 15.0f / x17;
        switch (mBeat) {
        case 0:
            if (al::getRandom(0, 2) == 1) {
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStage3Beat1_3")->mTempoRatio = x18;
            } else {
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStage3Beat2_3")->mTempoRatio = x18;
            }
            break;
        case 1: case 4:
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStage3Beat1_1")->mTempoRatio = x18;
            break;
        case 2: case 3: case 5:
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStage3Beat1_2")->mTempoRatio = x18;
            break;
        default:
            break;
        }
        if (al::getRandom(0, 8) == 1) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStageRandom1")->mTempoRatio = x18;
        if (al::getRandom(0, 0xC) == 1) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatStageRandom2")->mTempoRatio = x18;
    }
    al::Se* se = al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyBeatBlockTrgSub");
    if (mOrder == 0) {
        al::setSeParam(se, 0, 0);
        return;
    }
    al::setSeParam(se, 0, 2);
    return;
}
