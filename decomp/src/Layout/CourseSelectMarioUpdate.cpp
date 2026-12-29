#include "Layout/CourseSelectMarioUpdate.hpp"

#include "Layout/CourseSelectMario.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectMarioNrvRunIn.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void CourseSelectMario::update(CourseSelectPlayer* player)
{
    if (al::isNerve((al::LiveActor*)this, &sCourseSelectMarioNrvRunIn)) return;
    f32 x7 = player->calcCoursePos();
    s32 runDirection = player->getRunDirection();
    if (mDirection != runDirection) {
        mDirection = runDirection;
        if (runDirection == 0) {
            al::startPaneGroupAnim(this, "Icon", "Wait", 0);
        } else if (runDirection == 1) {
            al::startPaneGroupAnim(this, "Icon", "Backward", 0);
        } else if (runDirection == 2) {
            al::startPaneGroupAnim(this, "Icon", "Forward", 0);
        }
    }
    setCoursePos(x7);
}
