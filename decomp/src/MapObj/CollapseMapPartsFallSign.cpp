#include "MapObj/CollapseMapPartsFallSign.hpp"

#include "Boss/KoopaStateJumpSuper.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CollapseMapPartsNrvBreak.hpp"
#include "Library/Nerve/CollapseMapPartsNrvFallSign.hpp"
#include "Library/Nerve/CollapseMapPartsNrvTouch.hpp"
#include "Library/Nerve/CollapseMapPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/CollapseBreakMapParts.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void CollapseMapPartsNrvFallSign::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f shakeOffset;
    sead::Vector3f shakeTrans;
    sead::Vector3f vector;
    CollapseMapParts* host = (CollapseMapParts*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        if (!host->mIsExistFallSign) goto L11;
        al::tryStartAction(host, "FallSign");
    }
    if (host->mIsExistFallSign) goto L2D;
L11:;
    vector.setMul(sead::Vector3f::ey, sinF(al::calcNerveValue(host, host->mFallDelay, 0.0f, 9.424778f)) * 5.0f);
    shakeOffset = vector;
    vector2.setAdd(host->mInitTrans, shakeOffset);
    shakeTrans = vector2;
    al::setTrans(host, shakeTrans);
L2D:;
    bool v11 = al::isGreaterEqualStep(host, host->mIsExistFallSign ? host->mFallSignTime : host->mFallDelay);
    if (!v11 || (!al::isNerve(host, &sCollapseMapPartsNrvWait) && !al::isNerve(host, &sCollapseMapPartsNrvTouch) && !al::isNerve(host, &sCollapseMapPartsNrvFallSign))) return;
    al::startNerveAction(host, "Fall");
    al::invalidateClipping(host);
}

void CollapseMapParts::startFall()
{
    if (!al::isNerve(this, &sCollapseMapPartsNrvWait) && !al::isNerve(this, &sCollapseMapPartsNrvTouch) && !al::isNerve(this, &sCollapseMapPartsNrvFallSign)) return;
    al::startNerveAction(this, "Fall");
    al::invalidateClipping(this);
}

void CollapseMapParts::startBreak()
{
    if (al::isNerve(this, &sCollapseMapPartsNrvBreak)) return;
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x5 = vector3f->x;
    f32 y = vector3f->y;
    mInitTrans.z = vector3f->z;
    mInitTrans.x = x5;
    mInitTrans.y = y;
    al::startNerveAction(this, "Break");
    al::invalidateClipping(this);
}

const char* CollapseMapPartsNrvWait::getActionName()
{
    return "Wait";
}

void CollapseMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    CollapseMapParts* host = (CollapseMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateClipping(host);
}

const char* CollapseMapPartsNrvTouch::getActionName()
{
    return "Touch";
}

void CollapseMapPartsNrvTouch::execute(al::NerveKeeper* a1)
{
    CollapseMapParts* host = (CollapseMapParts*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mFallDelay - host->mFallSignTime)) return;
    al::startNerveAction(host, "FallSign");
}

const char* CollapseMapPartsNrvFallSign::getActionName()
{
    return "FallSign";
}

const char* CollapseBreakMapPartsNrvBreak::getActionName()
{
    return "Break";
}

void CollapseBreakMapPartsNrvBreak::execute(al::NerveKeeper* a1)
{
    CollapseBreakMapParts* host = (CollapseBreakMapParts*)a1->mHost;
    if (al::isFirstStep(host)) al::hideModelIfShow(host);
    al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocity(host, 0.9f);
    if (!al::isActionEnd(host->mBreakModel)) return;
    al::startHitReactionDisappear(host);
    al::LiveActor* breakModel = host->mBreakModel;
    breakModel->kill();
    host->kill();
}
