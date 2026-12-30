#include "MapObj/RollingShakeMapParts.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/RollingShakeMapPartsNrvShake.hpp"
#include "Library/Nerve/RollingShakeMapPartsNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool RollingShakeMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerRollingAttack(msg) || !al::isNerve(this, &sRollingShakeMapPartsNrvWait)) return false;
    al::setNerve(this, &sRollingShakeMapPartsNrvShake);
    al::invalidateClipping(this);
    return true;
}

void RollingShakeMapParts::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sRollingShakeMapPartsNrvWait, 0);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void RollingShakeMapPartsNrvShake::execute(al::NerveKeeper* a1)
{
    ((RollingShakeMapParts*)a1->mHost)->exeShake();
}

RollingShakeMapParts::RollingShakeMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInitQuat = *&sead::Quatf::unit;
}

void RollingShakeMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    RollingShakeMapParts* host = (RollingShakeMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}
