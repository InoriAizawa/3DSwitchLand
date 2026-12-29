#include "Scene/CourseSelectStateExit.hpp"

#include "Library/Nerve/CourseSelectStateExitNrvEnterCourse.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExitEnter.hpp"
#include "Sequence/ProductStageStartParam.hpp"

void CourseSelectStateExit::init()
{
    initNerve(&sCourseSelectStateExitNrvEnterCourse, 0);
}

CourseSelectStateExit::CourseSelectStateExit(CourseSelectScene* scene, ProductStageStartParam* startParam)
{
    mScene = scene;
    mStartParam = startParam;
}
