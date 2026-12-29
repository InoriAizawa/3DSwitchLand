#include "Sequence/ProductStageStartParamParts.hpp"

#include "Layout/CourseList.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/PlaySessionBegin.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

ProductStageStartParam::ProductStageStartParam()
{
    mWorldIndex = 0;
    mCourseIndex = 0;
    mScenario = 1;
}

CourseType ProductStageStartParam::getCourseType()
{
    return rp::getCourseList()->getCourseType(mWorldIndex, mCourseIndex);
}

s32 ProductStageStartParam::getScenario()
{
    return mScenario;
}

s32 ProductStageStartParam::getWorldIndex()
{
    return mWorldIndex;
}

s32 ProductStageStartParam::getCourseIndex()
{
    return mCourseIndex;
}

const char* ProductStageStartParam::getStageName()
{
    s32 courseId[2];
    CourseId::fromStartParam((CourseId*)courseId, this);
    if (!((CourseId*)courseId)->isMysteryBox()) return rp::getCourseList()->getStageName(mWorldIndex, mCourseIndex);
    return getMysteryBoxStageName(rp::getMysteryBoxData()->mStageType);
}
