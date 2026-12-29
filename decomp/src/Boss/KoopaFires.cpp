#include "Boss/KoopaFires.hpp"

#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Player/PlayerFireBall.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

KoopaFires::KoopaFires(void* parts, const al::ActorInitInfo& info, const char* fireName, s32 num)
{
    KoopaFire* fire;
    mFires = NULL;
    mMaxFireNum = 0;
    mFirstFireIndex = 0;
    mFireNum = 0;
    mScaleRate = 1.0f;
    mSpeedRate = 1.0f;
    if (num > 0) {
        void* buffer = allocFromHeap(num << 2, NULL, 4);
        if (buffer) {
            mFireNum = 0;
            mFires = (KoopaFire**)buffer;
            mMaxFireNum = num;
            mFirstFireIndex = 0;
        }
    }
    for (s32 i = 0; i < num; i++) {
        fire = new KoopaFire(fireName);
        al::initCreateActorNoPlacementInfo((al::LiveActor*)fire, info);
        s32 fireNum = mFireNum;
        s32 maxFireNum = mMaxFireNum;
        if (fireNum < maxFireNum) {
            mFireNum = fireNum + 1;
            s32 fireIndex = fireNum + mFirstFireIndex;
            if (fireIndex >= maxFireNum) fireIndex -= maxFireNum;
            mFires[fireIndex] = fire;
        }
    }
}
