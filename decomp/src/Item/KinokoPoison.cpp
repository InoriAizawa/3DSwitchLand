#include "Item/KinokoPoison.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Item/ItemStateMove.hpp"
#include "Item/KinokoPoisonFunctor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KinokoPoisonNrvAppear.hpp"
#include "Library/Nerve/KinokoPoisonNrvMove.hpp"
#include "Library/Nerve/KinokoPoisonNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoPoisonNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoPoisonNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003B6ED4;
extern s32 data_003B6ED8;
extern u8 data_003B6EDC[];

void KinokoPoison::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    al::initActorWithArchiveName(this, info, "KinokoPoison", NULL);
    al::initNerve(this, &sKinokoPoisonNrvWait, 4);
    mMoveParam = new ItemMoveParam();
    ItemStateAppearOnSpot* stateAppear = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)stateAppear, &sKinokoPoisonNrvAppear, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpAbove* statePopUpAbove = new ItemStateAppearPopUpAbove(this, mMoveParam, false, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpAbove, &sKinokoPoisonNrvPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpForward* statePopUpForward = new ItemStateAppearPopUpForward(this, mMoveParam, false, false);
    al::initNerveState(this, (al::NerveStateBase*)statePopUpForward, &sKinokoPoisonNrvPopUpFront, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    ItemStateMove* stateMove = new ItemStateMove(this, mMoveParam);
    al::initNerveState(this, (al::NerveStateBase*)stateMove, &sKinokoPoisonNrvMove, "\210\332\223\256" /* 移動 */);
    copy<2>(&functorBase.mFunction, (void*)data_003B6EDC);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B3C;
    functorBase.mObject = this;
    s32 v18 = data_003B6ED4;
    s32 v19 = data_003B6ED8;
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5EAC;
    functorBase2.mObject = this;
    functorBase2.mFunction = v18;
    functorBase2.mFunctionAdjustment = v19;
    rp::initItemAppearByStageSwitch(this, info, functorBase2, functorBase);
}

KinokoPoison::KinokoPoison(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
}

void KinokoPoisonNrvWait::execute(al::NerveKeeper* a1)
{
    KinokoPoison* host = (KinokoPoison*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
