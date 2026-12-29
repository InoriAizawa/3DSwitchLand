#include "Scene/CourseSelectPlayerTryRun.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRun.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunEnd.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Types.hpp"

bool CourseSelectPlayer::tryRun(s32 courseIndex, s32 isRunOn)
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait)) {
        v2 = al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunEnd);
        if (!v2) return v2;
    }
    if (al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunEnd) && al::isSameSign(mTargetTrans.x - al::getTrans(mActor).x, (f32)(courseIndex - mCourseIndex)) == 0.0f) {
        v2 = false;
    } else {
        if (al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait) || (al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunEnd) && al::isGreaterStep((al::IUseNerve*)this, 0))) mRunStep = 0;
        setTargetCourse(courseIndex, isRunOn);
        al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRun);
        v2 = true;
    }
    return v2;
}
