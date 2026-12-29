#include "Library/MapObj/FallMapParts.hpp"

#include "Boss/KoopaStateJumpSuper.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/FallMapPartsTypes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__NrvFallMapParts__FallMapPartsNrvAppear.hpp"
#include "Library/Nerve/al__NrvFallMapParts__FallMapPartsNrvEnd.hpp"
#include "Library/Nerve/al__NrvFallMapParts__FallMapPartsNrvFall.hpp"
#include "Library/Nerve/al__NrvFallMapParts__FallMapPartsNrvFallSign.hpp"
#include "Library/Nerve/al__NrvFallMapParts__FallMapPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::FallMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isMsg52(msg) == 0) {
        if (!al::isMsgPlayerFloorTouch(msg) || !al::isNerve(this, &sFallMapPartsNrvWait)) return false;
        al::setNerve(this, &sFallMapPartsNrvFallSign);
        al::invalidateClipping(this);
    } else {
        al::setNerve(this, &sFallMapPartsNrvEnd);
    }
    return true;
}

void al::FallMapParts::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mInitialTrans.x = vector3f->x;
    mInitialTrans.y = vector3f->y;
    mInitialTrans.z = vector3f->z;
    al::tryGetArg0(&mFallTime, info);
    al::initNerve(this, &sFallMapPartsNrvWait, 0);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

al::FallMapParts::FallMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mInitialTrans.x = sead::Vector3f::zero.x;
    mInitialTrans.y = y;
    mInitialTrans.z = z;
    mFallTime = 0x3C;
    mIsFallSignAction = false;
}

s32 al::isMsg52(u32 a1)
{
    return (s32)a1 == 0x34 ? 1 : 0;
}

void al::NrvFallMapParts::FallMapPartsNrvEnd::execute(al::NerveKeeper* a1)
{
    al::FallMapParts* host = (al::FallMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartActionIfExist(host, "End");
        al::hideModel(host);
        al::invalidateCollisionParts(host);
        al::setVelocityZero(host);
    }
    if (!al::isGreaterStep(host, 0x3C)) return;
    al::setTrans(host, host->mInitialTrans);
    al::resetPosition(host);
    al::showModel(host);
    al::setNerve(host, &sFallMapPartsNrvAppear);
}

void al::NrvFallMapParts::FallMapPartsNrvFall::execute(al::NerveKeeper* a1)
{
    al::FallMapParts* host = (al::FallMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartActionIfExist(host, "Fall");
        al::startSeByAction(&((al::IUseAudioKeeper&)*host), "FallStart");
        al::setTrans(host, host->mInitialTrans);
    }
    al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocity(host, 0.9f);
    if (!al::isGreaterStep(host, host->mFallTime)) return;
    al::setNerve(host, &sFallMapPartsNrvEnd);
}

void al::NrvFallMapParts::FallMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    al::FallMapParts* host = (al::FallMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}

void al::NrvFallMapParts::FallMapPartsNrvAppear::execute(al::NerveKeeper* a1)
{
    al::FallMapParts* host = (al::FallMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateCollisionParts(host);
        if (!al::tryStartActionIfExist(host, "Appear")) goto L12;
    }
    if (!al::isActionEnd(host)) return;
L12:;
    al::setNerve(host, &sFallMapPartsNrvWait);
}

void al::NrvFallMapParts::FallMapPartsNrvFallSign::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f shakenTrans;
    sead::Vector3f vector;
    bool v9;
    al::FallMapParts* host = (al::FallMapParts*)a1->mHost;
    if (al::isFirstStep(host)) host->mIsFallSignAction = al::tryStartActionIfExist(host, "FallSign");
    if (!host->mIsFallSignAction) {
        vector.setMul(sead::Vector3f::ey, sinF(al::calcNerveValue(host, 0xA, 0.0f, 9.424778f)) * 3.0f);
        vector2 = vector;
        vector3.setAdd(host->mInitialTrans, vector2);
        shakenTrans = vector3;
        al::setTrans(host, shakenTrans);
    }
    if (!host->mIsFallSignAction) {
        v9 = al::isGreaterEqualStep(host, 0xA);
    } else {
        v9 = al::isActionEnd(host);
    }
    if (!v9) return;
    al::setNerve(host, &sFallMapPartsNrvFall);
}
