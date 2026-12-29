#include "Enemy/KillerBase.hpp"
#include "Enemy/KillerMagnum.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KillerBaseNrvExplosion.hpp"
#include "Library/Nerve/KillerBaseNrvFly.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/MarinePlant.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

KillerBase::KillerBase(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mGenerator = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    f32 x5 = sead::Vector3f::ez.x;
    f32 y2 = sead::Vector3f::ez.y;
    f32 z2 = sead::Vector3f::ez.z;
    mPrepareStep = 0;
    mShakeStep = 0;
    mShotWaitStep = 0;
    mLifeStep = 0;
    mInitFront.x = x5;
    mInitFront.y = y2;
    mInitFront.z = z2;
    mSpeed = 0.0f;
    mIsCollide = false;
}

void KillerBaseNrvFly::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    KillerBase* host = (KillerBase*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startActionAtRandomFrame(host, "Wait");
        vector.setMul(host->mInitFront, host->mSpeed);
        vector2 = vector;
        al::setVelocity(host, vector2);
    }
    if (!al::isGreaterEqualStep(host, host->mLifeStep)) return;
    al::setNerve(host, &sKillerBaseNrvExplosion);
}

void KillerBaseNrvExplosion::execute(al::NerveKeeper* a1)
{
    KillerBase* host = (KillerBase*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Explosion");
        al::setVelocityZero(host);
    }
    if (!al::isActionEnd(host)) return;
    host->kill();
}
