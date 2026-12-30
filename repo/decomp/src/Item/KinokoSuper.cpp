#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOut.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateMove.hpp"
#include "Item/KinokoSuper.hpp"
#include "Item/KinokoSuperAppear.hpp"
#include "Item/KinokoSuperFunctor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KinokoSuperNrvAppearOnSpot.hpp"
#include "Library/Nerve/KinokoSuperNrvMove.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpStop.hpp"
#include "Library/Nerve/KinokoSuperNrvTakeOut.hpp"
#include "Library/Nerve/KinokoSuperNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern s32 data_003B6FA4;
extern s32 data_003B6FA8;
extern u8 data_003B6FAC[];

void KinokoSuper::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    ItemStateAppearPopUpForward* p3;
    if (rp::tryInitMysteryBoxKind(this, info)) {
        al::initActorWithArchiveName(this, info, "KinokoSuper", NULL);
        al::initNerve(this, &sKinokoSuperNrvWait, 6);
        mMoveParam = new ItemMoveParam();
        mScaleState = rp::createItemScaleState();
        p3 = new ItemStateAppearPopUpForward(this, mMoveParam, false, false);
        ItemStateAppearOnSpot* p4 = new ItemStateAppearOnSpot(this);
        al::initNerveState(this, (al::NerveStateBase*)p4, &sKinokoSuperNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
        ItemStateAppearPopUpAbove* p5 = new ItemStateAppearPopUpAbove(this, mMoveParam, false, false);
        al::initNerveState(this, (al::NerveStateBase*)p5, &sKinokoSuperNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
        al::initNerveState(this, (al::NerveStateBase*)p3, &sKinokoSuperNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
        al::initNerveState(this, (al::NerveStateBase*)p3, &sKinokoSuperNrvPopUpStop, "\222\265\202\313\217\343\202\260\217\157\214\273(\222\342\216\176)" /* 跳ね上げ出現(停止) */);
        ItemStateAppearTakeOut* p6 = new ItemStateAppearTakeOut(this, mMoveParam);
        al::initNerveState(this, (al::NerveStateBase*)p6, &sKinokoSuperNrvTakeOut, "\216\346\202\350\217\157\202\265\217\157\214\273" /* 取り出し出現 */);
        ItemStateMove* p7 = new ItemStateMove(this, mMoveParam);
        al::initNerveState(this, (al::NerveStateBase*)p7, &sKinokoSuperNrvMove, "\210\332\223\256" /* 移動 */);
        copy<2>(&functorBase.mFunction, (void*)data_003B6FAC);
        field<s32>(&functorBase, 0x0) = (s32)data_003D5B0C;
        functorBase.mObject = this;
        s32 v25 = data_003B6FA4;
        s32 v26 = data_003B6FA8;
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5EAC;
        functorBase2.mObject = this;
        functorBase2.mFunction = v25;
        functorBase2.mFunctionAdjustment = v26;
        rp::initItemAppearByStageSwitch(this, info, functorBase2, functorBase);
    }
}

KinokoSuper::KinokoSuper(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

void KinokoSuperNrvWait::execute(al::NerveKeeper* a1)
{
    KinokoSuper* host = (KinokoSuper*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
