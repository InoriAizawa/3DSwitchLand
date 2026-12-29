#include "Library/Nerve/CourseSelectCourseNrvOpen.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseMiniatureNrvOpen.hpp"
#include "Library/Nerve/CourseMiniatureNrvOpenBox.hpp"
#include "Library/Nerve/CourseMiniatureNrvWait.hpp"
#include "Library/Nerve/CourseSelectCourseNrvBoardEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseMiniatureReaction.hpp"
#include "Scene/CourseSelectCourse.hpp"

void CourseMiniature::startOpen()
{
    if (!mLockModel) {
        al::setNerve(this, &sCourseMiniatureNrvOpen);
        return;
    }
    al::setNerve(this, &sCourseMiniatureNrvOpenBox);
}

bool CourseMiniature::isWait()
{
    return al::isNerve(this, &sCourseMiniatureNrvWait);
}

void CourseSelectCourseNrvOpen::execute(al::NerveKeeper* a1)
{
    CourseSelectCourse* host = (CourseSelectCourse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mMiniature->startOpen();
    if (!host->mMiniature->isWait()) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectCourseNrvBoardEnd);
}
