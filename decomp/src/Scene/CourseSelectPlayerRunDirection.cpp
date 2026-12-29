#include "Scene/CourseSelectPlayerRunDirection.hpp"

#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRun.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunEnd.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunFromWorld.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunToWorld.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvWorldChange.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerTryRun.hpp"
#include "Types.hpp"

s32 CourseSelectLayout::getTouchedWorld()
{
    s32 decidedWorld;
    if (mWorldButton->isDecided()) {
        decidedWorld = mWorldButton->mDecidedWorld;
    } else {
        decidedWorld = -1;
    }
    return decidedWorld;
}

bool CourseSelectPlayer::isRunnable()
{
    bool v2;
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait)) {
        v2 = al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunEnd);
        if (!v2) return v2;
    }
    v2 = true;
    return v2;
}

s32 CourseSelectPlayer::getRunDirection()
{
    bool v5;
    if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait)) {
        if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRun) && !al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunEnd)) {
            if (!al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunFromWorld)) {
                v5 = al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvRunToWorld);
                if (!v5) return v5;
            }
            sead::Vector3f* vector3f = &al::getRotate(mActor);
            f32 rotateY = vector3f->y;
            if (rotateY >= -70.0f) {
                if (rotateY <= 70.0f) return 0;
                return 2;
            }
        } else {
            s32 prevIndex = mPrevCourseIndex;
            s32 courseIndex = mCourseIndex;
            if (prevIndex <= courseIndex) {
                if (prevIndex >= courseIndex) return 0;
                return 2;
            }
        }
        v5 = true;
        return v5;
    }
    return 0;
}
