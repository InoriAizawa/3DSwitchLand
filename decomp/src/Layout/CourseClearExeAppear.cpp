#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ActionSeCtrl.hpp"
#include "Layout/CourseClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseClearNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

// The effect depends on the last digit of the time left: 1 crackers, 3 fireworks, 6 balloons.
void CourseClear::exeAppear()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::startLayoutAnim(this, "Appear");

        const char* seActionName = NULL;
        mAppearEffectName = "AppearNormal";
        switch (getTimeLeftToShow() % 10) {
        case 1:
            seActionName = "AppearCracker";
            mAppearEffectName = "AppearC";
            break;
        case 3:
            seActionName = "AppearFirework";
            mAppearEffectName = "AppearA";
            break;
        case 6:
            seActionName = "AppearBalloon";
            mAppearEffectName = "AppearB";
            break;
        default:
            mAppearEffectName = "AppearNormal";
            break;
        }
        if (mIsLastCourse) {
            seActionName = NULL;
            mAppearEffectName = "AppearNormal";
        }

        al::tryEmitEffect(this, mAppearEffectName, NULL);
        if (seActionName) mActionSeCtrl->startAction(seActionName);
    }
    if (al::isLayoutAnimEnd(this)) al::setNerve((al::LiveActor*)this, &sCourseClearNrvWait);
}
