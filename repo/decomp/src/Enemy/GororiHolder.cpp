#include "Enemy/GororiHolder.hpp"

#include "Enemy/Gorori.hpp"
#include "Enemy/GororiParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GororiNrvPrepare.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

GororiHolder::GororiHolder(s32 num, bool isBig, const al::ActorInitInfo& info)
{
    void* gorori_;
    mIsBig = isBig;
    mGororis.mPtrNum = 0;
    mGororis.mPtrNumMax = 0;
    mGororis.mPtrs = NULL;
    sead::allocatePtrArrayBuffer(&mGororis, num, NULL, 4);
    for (s32 i = 0; i < num; i++) {
        if (mIsBig == 1) {
            Gorori* bigGorori = new Gorori("\203\123\203\215\203\212(\221\345)" /* ゴロリ(大) */);
            gorori_ = bigGorori;
            (bigGorori)->initWithArchiveName("GororiBig", info);
            vcall<void>(gorori_, 0x18);
            al::invalidateClipping((al::LiveActor*)gorori_);
        } else {
            Gorori* smallGorori = new Gorori("\203\123\203\215\203\212" /* ゴロリ */);
            gorori_ = smallGorori;
            (smallGorori)->initWithArchiveName("Gorori", info);
            vcall<void>(gorori_, 0x18);
            al::invalidateClipping((al::LiveActor*)gorori_);
        }
        s32 ptrNum = mGororis.mPtrNum;
        if (ptrNum < mGororis.mPtrNumMax) {
            mGororis.mPtrs[ptrNum] = gorori_;
            mGororis.mPtrNum++;
        }
    }
}

void Gorori::initWithArchiveName(const char* archiveName, const al::ActorInitInfo& info)
{
    s32 b18[2];
    field<s32>(b18, 0x0) = 0;
    al::tryGetObjectName((const char**)b18, info);
    al::initActorPoseTQSV(this);
    al::initActorWithArchiveName(this, info, archiveName, NULL);
    mBreakModel = al::createBreakModel(this, info, NULL, "Break");
    al::initNerve(this, &sGororiNrvPrepare, 0);
    if (!al::isEqualString(al::getModelName(this), "GororiBig")) {
        rp::initItemCoin(this, info, 1);
    } else {
        rp::initItemCountUpCoin(this, info, 3);
    }
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Move", &mMoveEffectMtx);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Land", &mLandEffectMtx);
    makeActorAppeared();
    al::offCollide(this);
    al::hideShadow(this);
}
