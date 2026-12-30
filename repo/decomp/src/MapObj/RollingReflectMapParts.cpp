#include "MapObj/RollingReflectMapParts.hpp"

#include "Boss/KoopaStateJumpSuper.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveSmoothValue.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/RollingReflectMapPartsNrvReflect.hpp"
#include "Library/Nerve/RollingReflectMapPartsNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool RollingReflectMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isMsg14(msg) == 0 || !al::isNerve(this, &sRollingReflectMapPartsNrvWait)) return false;
    al::setNerve(this, &sRollingReflectMapPartsNrvReflect);
    al::invalidateClipping(this);
    return true;
}

void RollingReflectMapParts::init(const al::ActorInitInfo& info)
{
    al::initNerve(this, &sRollingReflectMapPartsNrvWait, 0);
    al::initMapPartsActor(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

RollingReflectMapParts::RollingReflectMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

s32 al::isMsg14(u32 a1)
{
    return (s32)a1 == 0xE ? 1 : 0;
}

void RollingReflectMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    RollingReflectMapParts* host = (RollingReflectMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}

void RollingReflectMapPartsNrvReflect::execute(al::NerveKeeper* a1)
{
    RollingReflectMapParts* host = (RollingReflectMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "Reflect");
    f32 amplitude = al::calcNerveSmoothValue(host, 0x1E, 0.1f, 0.0f);
    al::setScaleAll(host, 1.0f + sinF(al::modf(al::calcNerveValue(host, 0x1E, 0.0f, 1080.0f) + 360.0f, 360.0f) * 0.017453292f) * amplitude);
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sRollingReflectMapPartsNrvWait);
}
