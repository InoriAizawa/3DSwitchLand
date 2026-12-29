#include "Sequence/ProductStateStageParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterMarioInfo.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ProductStateStageNrvLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D14F4[];

void ProductStateStageNrvLoad::execute(al::NerveKeeper* a1)
{
    ((ProductStateStage*)a1->mHost)->exeLoad();
}

void ProductStateStage::init()
{
    mAudioKeeper = al::createAudioKeeper("ProductStateStage", 4);
    initNerve(&sProductStateStageNrvLoad, 0);
}

void ProductStateStage::appear()
{
    mIsDead = false;
    mTimeLeft = 0;
    mClearTime = 0;
    mIsBestTime = false;
    mIsKoopaLastDoor = false;
    al::setNerve((al::LiveActor*)this, &sProductStateStageNrvLoad);
}

void ProductStateStage::killForSoftReset()
{
    kill();
    WipeCurtain* wipeCurtain = mWipeCurtain;
    wipeCurtain->kill();
    al::WipeSimple* wipeCurtainLower = mWipeCurtainLower;
    wipeCurtainLower->kill();
    CounterMarioInfo* retryInfo = mRetryInfo;
    retryInfo->kill();
    mTimeLeft = 0;
    mClearTime = 0;
    mIsBestTime = false;
    mIsKoopaLastDoor = false;
}

ProductStateStage::ProductStateStage(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info)
{
    mProductSequence = productSequence;
    mNextStartParam = NULL;
    mStartParam = startParam;
    mStageScene = NULL;
    mInitializeThread = NULL;
    mWipeCurtain = NULL;
    mWipeCurtainLower = NULL;
    mRetryInfo = NULL;
    mTimeLeft = 0;
    mClearTime = 0;
    mIsBestTime = false;
    mIsKoopaLastDoor = false;
    mAudioKeeper = NULL;
    void* p = operator new(16);
    if (p) {
        new (p) ProductStageStartParam();
        field<s32>(p, 0x0) = (s32)data_003D14F4;
    }
    mNextStartParam = (ProductStageStartParam*)p;
    mWipeCurtain = new WipeCurtain("\203\112\201\133\203\145\203\223\203\217\203\103\203\166(\217\343\211\346\226\312)" /* カーテンワイプ(上画面) */, info);
    mWipeCurtainLower = new al::WipeSimple("\203\112\201\133\203\145\203\223\203\217\203\103\203\166(\211\272\211\346\226\312)" /* カーテンワイプ(下画面) */, "WipeCurtainD", info, NULL);
    mRetryInfo = new CounterMarioInfo("\203\212\203\147\203\211\203\103Info\211\346\226\312" /* リトライInfo画面 */, info);
}
