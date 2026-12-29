#include "MapObj/SwingMapParts.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SwingMapPartsNrvSwing.hpp"
#include "Library/Nerve/SwingMapPartsNrvWaitSwitch.hpp"
#include "Library/Nerve/SwingNeedleRollerNrvSwing.hpp"
#include "Library/Nerve/SwingNeedleRollerNrvWaitSwitch.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SwingMapPartsFunctor.hpp"
#include "MapObj/SwingNeedleRoller.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern s32 data_003BF47C;
extern s32 data_003BF480;

bool SwingMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!mIsStartByTouch || !al::isMsgPlayerFloorTouch(msg) || !al::isNerve(this, &sSwingMapPartsNrvWaitSwitch)) return false;
    al::setNerve(this, &sSwingMapPartsNrvSwing);
    return true;
}

void SwingMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    s32 touchArg[2];
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sSwingMapPartsNrvSwing, 0);
    sead::Quatf* quatf = &al::getQuat(this);
    mStartQuat.x = quatf->x;
    mStartQuat.y = quatf->y;
    mStartQuat.z = quatf->z;
    mStartQuat.w = quatf->w;
    mSwingMovement = new al::SwingMovement(info);
    rp::createChildSteps(info, this);
    field<s32>(touchArg, 0x0) = -1;
    al::tryGetArg7((s32*)touchArg, info);
    mIsStartByTouch = field<s32>(touchArg, 0x0) != -1 ? 1 : 0;
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    if (!mIsStartByTouch) {
        s32 v18 = data_003BF480;
        functorBase.mFunction = data_003BF47C;
        functorBase.mFunctionAdjustment = v18;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5BAC;
        functorBase.mObject = this;
        bool isListening = al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
        if (!isListening) goto L43;
    }
    al::setNerve(this, &sSwingMapPartsNrvWaitSwitch);
L43:;
    al::trySyncStageSwitchAppear(this);
}

SwingMapParts::SwingMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    mSwingMovement = NULL;
    mIsStartByTouch = false;
}

void SwingNeedleRoller::startByStageSwitch()
{
    if (!al::isNerve(this, &sSwingNeedleRollerNrvWaitSwitch)) return;
    al::setNerve(this, &sSwingNeedleRollerNrvSwing);
}

void SwingMapParts::control()
{
    al::setQuatRotatedXDirDegree(this, mStartQuat, mSwingMovement->mAngle);
}

void SwingMapPartsNrvSwing::execute(al::NerveKeeper* a1)
{
    (((SwingMapParts*)a1->mHost)->mSwingMovement)->updateNerve();
}

void SwingMapPartsNrvWaitSwitch::execute(al::NerveKeeper* a1)
{

}
