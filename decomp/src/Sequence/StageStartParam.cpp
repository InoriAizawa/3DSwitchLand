#include "Sequence/StageStartParam.hpp"

#include "Stage/CourseType.hpp"
#include "Types.hpp"

StageStartParam::StageStartParam()
{

}

CourseType StageStartParam::getCourseType()
{
    return cCourseType_Normal;
}

s32 StageStartParam::getScenario()
{
    return 1;
}

s32 StageStartParam::getWorldIndex()
{
    return 0;
}

s32 StageStartParam::getCourseIndex()
{
    return 0;
}

const char* StageStartParam::getStageName()
{
    return "";
}

s32 StageStartParam::vf1C()
{
    return 1;
}
