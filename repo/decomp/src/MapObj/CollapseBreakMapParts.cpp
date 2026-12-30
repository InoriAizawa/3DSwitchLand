#include "MapObj/CollapseBreakMapParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Nerve/CollapseBreakMapPartsNrvSign.hpp"
#include "Library/Nerve/CollapseBreakMapPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern sead::Vector3f* data_003BD780;
extern s32 data_003BD784;
extern sead::Vector3f* data_003BD788;
extern s32 data_003BD78C;

bool CollapseBreakMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerFloorTouch(msg) || !mIsFallByTouch) {
        if (al::isMsg53(msg) && mIsFallByMsg53 && (al::isNerve(this, &sCollapseBreakMapPartsNrvWait) || al::isNerve(this, &sCollapseBreakMapPartsNrvSign))) {
            if (mBreakModel->mFlags.mIsDead) {
                al::LiveActor* breakModel2 = mBreakModel;
                breakModel2->appear();
            }
            al::tryStartActionIfExist(mBreakModel, "Break");
            al::startNerveAction(this, "Fall");
            al::invalidateClipping(this);
        }
        return false;
    }
    if (al::isNerve(this, &sCollapseBreakMapPartsNrvWait)) {
        if (mBreakModel->mFlags.mIsDead) {
            al::LiveActor* breakModel = mBreakModel;
            breakModel->appear();
        }
        al::tryStartActionIfExist(mBreakModel, "Sign");
        al::startNerveAction(this, "Sign");
        al::invalidateClipping(this);
    }
    return true;
}

void CollapseBreakMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    sead::Vector3f vector5;
    const char* b94;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::initNerveAction(this, "Wait", &sCollapseBreakMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::calcUpDir(&vector2, this);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x17 = -vector2.z;
    f32 x18 = -vector2.y;
    vector3.x = -vector2.x;
    vector3.y = x18;
    vector3.z = x17;
    vector.setMul(vector3, al::getClippingRadius(this) * 0.5f);
    vector4 = vector;
    vector5.setAdd(*vector3f, vector4);
    mClippingCenter = vector5;
    al::setClippingInfo(this, &mClippingCenter, al::getClippingRadius(this));
    b94 = NULL;
    al::tryGetObjectName(&b94, info);
    al::initSubActorKeeperNoFile(this, info, 1);
    sead::Matrix34f* matrix34f = getBaseMtx();
    sead::FormatFixedSafeString<64> string("%sBreak", b94);
    al::PartsModel* partsModel = al::createPartsModel(this, info, "\224\152\211\363\203\202\203\146\203\213" /* 破壊モデル */, string.cstr(), matrix34f);
    mBreakModel = partsModel;
    al::registerSubActorSyncClipping(this, partsModel);
    al::LiveActor* breakModel = mBreakModel;
    breakModel->makeActorDead();
    al::tryGetArg0(&mFallTime, info);
    al::tryGetArg1(&mSignTime, info);
    if (al::tryGetArg2(&unk6C, info)) unk6C *= 0.01f;
    al::tryGetArg3(&mIsFallByMsg53, info);
    al::tryGetArg4(&mIsFallByTouch, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    if (al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info)) {
        sead::Vector3f* vector3f2 = data_003BD780;
        s32 v38 = data_003BD784;
        functorBase.mObject = this;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5D9C;
        functorBase.mFunction = (s32)vector3f2;
        functorBase.mFunctionAdjustment = v38;
        al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
    }
    if (al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info)) {
        sead::Vector3f* vector3f3 = data_003BD788;
        s32 v42 = data_003BD78C;
        functorBase2.mObject = this;
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5D9C;
        functorBase2.mFunction = (s32)vector3f3;
        functorBase2.mFunctionAdjustment = v42;
        al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), functorBase2);
    }
    if (al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info)) al::trySyncStageSwitchKill(this);
}

void CollapseBreakMapParts::kill()
{
    al::LiveActor::kill();
}

CollapseBreakMapParts::CollapseBreakMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSignTime = 0xA;
    mBreakModel = NULL;
    mFallTime = 0x3C;
    unk6C = 1.0f;
    mIsFallByMsg53 = false;
    mIsFallByTouch = true;
    mClippingCenter = *&sead::Vector3f::zero;
}

const char* CollapseBreakMapPartsNrvSign::vf08()
{
    return "Sign";
}

void CollapseBreakMapPartsNrvSign::execute(al::NerveKeeper* a1)
{
    CollapseBreakMapParts* host = (CollapseBreakMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::hideModelIfShow(host);
    if (al::isLessStep(host, 5)) {
        f32* transY = &al::getTransPtr(host)->y;
        *transY -= 4.0f;
    }
    if (!al::isGreaterEqualStep(host, host->mSignTime) || (!al::isNerve(host, &sCollapseBreakMapPartsNrvWait) && !al::isNerve(host, &sCollapseBreakMapPartsNrvSign))) return;
    if (host->mBreakModel->mFlags.mIsDead) {
        al::LiveActor* breakModel = host->mBreakModel;
        breakModel->appear();
    }
    al::tryStartActionIfExist(host->mBreakModel, "Break");
    al::startNerveAction(host, "Fall");
    al::invalidateClipping(host);
}

const char* CollapseBreakMapPartsNrvWait::vf08()
{
    return "Wait";
}

void CollapseBreakMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    CollapseBreakMapParts* host = (CollapseBreakMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}
