#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateMove.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Item/KinokoOneUpAppear.hpp"
#include "Item/KinokoOneUpFunctor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KinokoOneUpNrvAppearOnSpot.hpp"
#include "Library/Nerve/KinokoOneUpNrvMove.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpStop.hpp"
#include "Library/Nerve/KinokoOneUpNrvWait.hpp"
#include "Library/Nerve/KinokoOneUpNrvWaitFreeze.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern s32 data_003B6E14;
extern s32 data_003B6E18;
extern u8 data_003B6E1C[];

void KinokoOneUp::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    s32 b20[3];
    ItemStateAppearPopUpForward* p3;
    if (rp::tryInitMysteryBoxKind(this, info)) {
        al::initActorWithArchiveName(this, info, "KinokoOneUp", NULL);
        field<u8>(b20, 0x0) = 0;
        al::tryGetArg1((bool*)b20, info);
        if (field<u8>(b20, 0x0) == 0) {
            al::initNerve(this, &sKinokoOneUpNrvWait, 5);
        } else {
            al::initNerve(this, &sKinokoOneUpNrvWaitFreeze, 5);
        }
        mMoveParam = new ItemMoveParam();
        mScaleState = rp::createItemScaleState();
        p3 = new ItemStateAppearPopUpForward(this, mMoveParam, false, false);
        ItemStateAppearOnSpot* p4 = new ItemStateAppearOnSpot(this);
        al::initNerveState(this, (al::NerveStateBase*)p4, &sKinokoOneUpNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
        ItemStateAppearPopUpAbove* p5 = new ItemStateAppearPopUpAbove(this, mMoveParam, false, false);
        al::initNerveState(this, (al::NerveStateBase*)p5, &sKinokoOneUpNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
        al::initNerveState(this, (al::NerveStateBase*)p3, &sKinokoOneUpNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
        al::initNerveState(this, (al::NerveStateBase*)p3, &sKinokoOneUpNrvPopUpStop, "\222\265\202\313\217\343\202\260\217\157\214\273(\222\342\216\176)" /* 跳ね上げ出現(停止) */);
        ItemStateMove* p6 = new ItemStateMove(this, mMoveParam);
        al::initNerveState(this, (al::NerveStateBase*)p6, &sKinokoOneUpNrvMove, "\210\332\223\256" /* 移動 */);
        copy<2>(&functorBase2.mFunction, (void*)data_003B6E1C);
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5AFC;
        functorBase2.mObject = this;
        s32 v26 = data_003B6E14;
        s32 v27 = data_003B6E18;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5AFC;
        functorBase.mObject = this;
        functorBase.mFunction = v26;
        functorBase.mFunctionAdjustment = v27;
        rp::initItemAppearByStageSwitch(this, info, functorBase, functorBase2);
    }
}

KinokoOneUp::KinokoOneUp(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
    mClippingCenter = *&sead::Vector3f::zero;
}

void KinokoOneUpNrvWait::execute(al::NerveKeeper* a1)
{
    KinokoOneUp* host = (KinokoOneUp*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}

void KinokoOneUpNrvWaitFreeze::execute(al::NerveKeeper* a1)
{
    KinokoOneUp* host = (KinokoOneUp*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "WaitFreeze");
}
