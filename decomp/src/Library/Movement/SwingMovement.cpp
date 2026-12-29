#include "Library/Movement/SwingMovement.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__SwingMovementNrvMove.hpp"
#include "Library/Nerve/al__SwingMovementNrvStop.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Below 180 degrees it swings, up to 360 it rests at the top, above that it goes all the way around. Says whether it is at one of the ends.
bool al::SwingMovement::calcAngle()
{
    s32 isSwingEnd;
    f32 swingAngle = mSwingAngle;
    f32 phaseDegree = (f32)mStep * 360.0f / (f32)mCycleStep;
    if (swingAngle >= 180.0f) {
        if (swingAngle >= 360.0f) {
            mAngle = al::modf(phaseDegree * 2.0f + 360.0f, 360.0f);
            return false;
        }
        mAngle = sinF((al::modf(phaseDegree - -90.0f + 180.0f, 180.0f) + -90.0f) * 0.017453292f) * 180.0f;
        return false;
    }
    f32 x11 = sinF(phaseDegree * 0.017453292f);
    mAngle = x11 * mSwingAngle;
    s32 cycleStep = mCycleStep;
    s32 stepInCycle = mStep % cycleStep;
    if (stepInCycle != (s32)((s32)(cycleStep + ((u32)(cycleStep >> 0x1F) >> 0x1E)) >> 2)) {
        s32 v10 = cycleStep * 3;
        if (stepInCycle != (s32)((s32)(v10 + ((u32)(v10 >> 0x1F) >> 0x1E)) >> 2)) {
            isSwingEnd = 0;
            return isSwingEnd;
        }
    }
    isSwingEnd = 1;
    return isSwingEnd;
}

al::SwingMovement::SwingMovement(const al::ActorInitInfo& info)
{
    mSwingAngle = 90.0f;
    al::tryGetArg0(&mSwingAngle, info);
    mCycleStep = 0x78;
    al::tryGetArg1(&mCycleStep, info);
    mStartStepPercent = 0;
    al::tryGetArg2(&mStartStepPercent, info);
    mStep = toInt(((f32)mStartStepPercent - 25.0f) * 0.01f * (f32)mCycleStep);
    calcAngle();
    initNerve(&sSwingMovementNrvMove, 0);
}
