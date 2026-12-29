#include "Boss/KoopaStateJumpSuper.hpp"
#include "Enemy/KillerMagnum.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KillerBaseNrvFly.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

// Comes out of the launcher, shakes and waits before it is fired.
void KillerMagnum::exePrepare()
{
    if (al::isStep(this, mPrepareStep)) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeEmKillerMagnumPrepare");
    f32 x9 = al::calcNerveValue(this, mPrepareStep, -60.0f, 0.0f);
    s32 prepareStep = mPrepareStep;
    f32 prepareOffset = x9;
    f32 shakeRate = al::calcNerveRate(this, prepareStep, prepareStep + mShakeStep);
    f32 shakeOffset = sinF(shakeRate * 3.1415927f * 4.0f) * (1.0f - shakeRate) * 20.0f;
    al::getTransPtr(this)->setMulAdd(prepareOffset + shakeOffset, mInitFront, mInitTrans);
    if (!al::isGreaterEqualStep(this, mPrepareStep + mShakeStep + mShotWaitStep)) return;
    if (!al::isFirstStep(this)) al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeEmKillerMagnumFire");
    al::setNerve(this, &sKillerBaseNrvFly);
}
