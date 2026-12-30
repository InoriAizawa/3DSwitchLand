#include "MapObj/RailMoveMapParts.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvMove.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvMoveSign.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailMoveMovement.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/RailMoveMapPartsFunctor.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003BF034;
extern s32 data_003BF038;
extern s32 data_003BF03C;
extern s32 data_003BF040;

void RailMoveMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase standByFunctor;
    s32 b30[1];
    al::FunctorBase moveStartFunctor;
    al::initNerveAction(this, "StandBy", &sRailMoveMapPartsNerveActionCollector, 1);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    }
    void* moveMovement = operator new(0x18);
    if (moveMovement) {
        field<s32>(b30, 0x0) = (s32)"Arg1";
        new (moveMovement) al::RailMoveMovement(this, info, "Arg0", (const char*)field<s32>(b30, 0x0));
    }
    al::initNerveState(this, (al::NerveStateBase*)moveMovement, &sRailMoveMapPartsNrvMove, "\203\214\201\133\203\213\210\332\223\256" /* レール移動 */);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v20 = data_003BF034;
    s32 v21 = data_003BF038;
    moveStartFunctor.mObject = this;
    field<s32>(&moveStartFunctor, 0x0) = (s32)data_003D5C8C;
    moveStartFunctor.mFunction = v20;
    moveStartFunctor.mFunctionAdjustment = v21;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), moveStartFunctor) && al::isNerve(this, &sRailMoveMapPartsNrvStandBy)) al::startNerveAction(this, "MoveSign");
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    s32 v28 = data_003BF03C;
    s32 v29 = data_003BF040;
    standByFunctor.mObject = this;
    field<s32>(&standByFunctor, 0x0) = (s32)data_003D5C8C;
    standByFunctor.mFunction = v28;
    standByFunctor.mFunctionAdjustment = v29;
    if (al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), standByFunctor) && al::isNerve(this, &sRailMoveMapPartsNrvMove)) al::startNerveAction(this, "StandBy");
    if (al::isExistShadow(this)) {
        field<u8>(b30, 0x0) = 0;
        al::tryGetArg7((bool*)b30, info);
        if (field<u8>(b30, 0x0) == 0) al::hideShadow(this);
    }
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void RailMoveMapParts::control()
{
    if (mSwitchKeepOnAreaGroup) {
        sead::Vector3f* trans = &al::getTrans(this);
        mSwitchKeepOnAreaGroup->update(*trans);
    }
    if (!mSwitchOnAreaGroup) return;
    sead::Vector3f* trans2 = &al::getTrans(this);
    mSwitchOnAreaGroup->update(*trans2);
}

RailMoveMapParts::RailMoveMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
}

const char* RailMoveMapPartsNrvMove::vf08()
{
    return "Move";
}

void RailMoveMapPartsNrvMove::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((RailMoveMapParts*)a1->mHost);
}

const char* RailMoveMapPartsNrvStandBy::vf08()
{
    return "StandBy";
}

void RailMoveMapPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}

const char* RailMoveMapPartsNrvMoveSign::vf08()
{
    return "MoveSign";
}

void RailMoveMapPartsNrvMoveSign::execute(al::NerveKeeper* a1)
{
    RailMoveMapParts* host = (RailMoveMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "MoveSign");
    if (!al::isActionEnd(host)) return;
    al::startNerveAction(host, "Move");
}
