#include "Item/ItemAppear.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunToWorld.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Types.hpp"

// Runs out of this world to the next or the one before.
bool CourseSelectPlayer::tryRunToWorld(s32 courseIndex)
{
    bool v = al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait);
    if (v) {
        mRunStep = 0;
        setTargetCourse(courseIndex, false);
        al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunToWorld);
        v = true;
    }
    return v;
}
