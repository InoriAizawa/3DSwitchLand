#include "MapObj/BlockQuestionLong.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockQuestionLongNrvBlockItem.hpp"
#include "Library/Nerve/BlockQuestionLongNrvFix.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003BD168;
extern s32 data_003BD16C;

void BlockStateItem::setAppearFunctor(const al::FunctorBase& functor)
{
    mAppearFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}

bool BlockQuestionLong::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isInWater(al::getTrans(this)) && al::isNerve(this, &sBlockQuestionLongNrvFix) && mHitSeInterval <= 0) {
        if (al::isMsgUpperPunch(msg)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjBlockHittedHeadSolid");
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDummyForVoiceStop");
            mHitSeInterval = 3;
        }
        if (al::isMsgPlayerRollingAttack(msg)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeOjBlockHittedHeadSolid");
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SePvDummyForVoiceStop");
            mHitSeInterval = 3;
        }
    }
    return mStateBlockItem->receiveMsg(msg, other, self);
}

void BlockQuestionLong::init(const al::ActorInitInfo& info)
{
    f32 shadowScale;
    f32 shadowLength;
    al::FunctorBase functorBase;
    sead::Vector3f shadowSize;
    al::initActorWithArchiveName(this, info, "BlockQuestionLong", NULL);
    al::initNerve(this, &sBlockQuestionLongNrvBlockItem, 1);
    BlockStateItem* stateBlockItem = new BlockStateItem(this, info, "BlockQuestionLong", false, false);
    mStateBlockItem = stateBlockItem;
    al::initNerveState(this, (al::NerveStateBase*)stateBlockItem, &sBlockQuestionLongNrvBlockItem, "BlockItem");
    s32 v8 = data_003BD16C;
    functorBase.mFunction = data_003BD168;
    functorBase.mFunctionAdjustment = v8;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5C9C;
    functorBase.mObject = this;
    mStateBlockItem->setAppearFunctor(functorBase);
    mStateBlockItem->mIsHitByRolling = true;
    shadowLength = 1500.0f;
    shadowScale = 100.0f;
    if (al::tryGetArg4(&shadowLength, info) || al::tryGetArg5(&shadowScale, info)) {
        f32 x23 = shadowScale * 0.01f;
        shadowScale = x23;
        if (!(x23 > 0.0f)) {
            al::hideShadow(this);
        } else {
            f32 shadowLength2 = shadowLength;
            shadowSize.z = x23 * 100.0f;
            shadowSize.x = x23 * 300.0f;
            shadowSize.y = shadowLength2;
            al::setShadowSize(this, shadowSize, 0);
        }
    }
    for (s32 i = 0; i < 2; i++) {
        rp::initItemCountUpCoin(this, info, 1);
    }
    makeActorAppeared();
}

BlockQuestionLong::BlockQuestionLong(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
    mHitSeInterval = 0;
}

void BlockQuestionLongNrvFix::execute(al::NerveKeeper* a1)
{
    BlockQuestionLong* host = (BlockQuestionLong*)a1->mHost;
    s32 hitSeInterval = host->mHitSeInterval;
    if (hitSeInterval > 0) host->mHitSeInterval = hitSeInterval - 1;
}

void BlockQuestionLongNrvBlockItem::execute(al::NerveKeeper* a1)
{
    BlockQuestionLong* host = (BlockQuestionLong*)a1->mHost;
    if (al::isFirstStep(host)) al::startVisAnim(host, "Wait");
    if (!al::updateNerveState(host)) return;
    al::tryStartAction(host, "Wait");
    al::startVisAnim(host, "Fix");
    al::setNerve(host, &sBlockQuestionLongNrvFix);
}
