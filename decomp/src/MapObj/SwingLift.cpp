#include "MapObj/SwingLift.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SwingLiftNrvStandBy.hpp"
#include "Library/Nerve/SwingLiftNrvSwing.hpp"
#include "Library/Nerve/SwingMapPartsNrvSwing.hpp"
#include "Library/Nerve/SwingMapPartsNrvWaitSwitch.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/SwingMapParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BF454;
extern s32 data_003BF458;

void SwingMapParts::startByStageSwitch()
{
    if (!al::isNerve(this, &sSwingMapPartsNrvWaitSwitch)) return;
    al::setNerve(this, &sSwingMapPartsNrvSwing);
}

bool SwingLift::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mIsStartByTouch || !al::isMsgPlayerFloorTouch(msg) || !al::isNerve(this, &sSwingLiftNrvStandBy)) return false;
    al::startHitReactionStart(this);
    al::setNerve(this, &sSwingLiftNrvSwing);
    return true;
}

void SwingLift::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    s32 touchArg;
    al::initActor(this, info);
    mSwingMovement = new al::SwingMovement(info);
    al::initNerve(this, &sSwingLiftNrvSwing, 0);
    al::initJointLocalZRotator(this, &mSwingAngle, "Swing");
    al::initJointLocalZRotator(this, &mStepAngle, "Step");
    touchArg = -1;
    al::tryGetArg7(&touchArg, info);
    mIsStartByTouch = touchArg != -1 ? 1 : 0;
    bool is10M = al::isObjectName(info, "SwingLift10M");
    if (is10M) is10M = true;
    mIs10M = is10M;
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (!mIsStartByTouch) {
        s32 v19 = data_003BF458;
        functorBase.mFunction = data_003BF454;
        functorBase.mFunctionAdjustment = v19;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5E7C;
        functorBase.mObject = this;
        bool isListening = al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
        if (!isListening) goto L40;
    }
    al::setNerve(this, &sSwingLiftNrvStandBy);
L40:;
    al::trySyncStageSwitchAppear(this);
}

void SwingLift::startByStageSwitch()
{
    if (!al::isNerve(this, &sSwingLiftNrvStandBy)) return;
    al::startHitReactionStart(this);
    al::setNerve(this, &sSwingLiftNrvSwing);
}

void SwingLift::control()
{
    f32 angle = mSwingMovement->mAngle;
    mSwingAngle = angle;
    mStepAngle = -angle;
}

void SwingLiftNrvSwing::execute(al::NerveKeeper* a1)
{
    ((SwingLift*)a1->mHost)->exeSwing();
}

SwingLift::SwingLift(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSwingMovement = NULL;
    mSwingAngle = 0.0f;
    mStepAngle = 0.0f;
    mIsStartByTouch = false;
    mPrevAngle = 0.0f;
    mIs10M = false;
}

void SwingLiftNrvStandBy::execute(al::NerveKeeper* a1)
{

}
