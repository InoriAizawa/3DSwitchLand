#include "Sequence/CourseIdUtil.hpp"

#include "Library/Scene/Scene.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

bool CourseId::isMysteryBox()
{
    s32 v;
    if (getCourseType() == cCourseType_MysteryBox) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

CourseId* CourseId::fromStartParam(CourseId* courseId, ProductStageStartParam* startParam)
{
    courseId->mWorldIndex = startParam->getWorldIndex();
    courseId->mCourseIndex = startParam->getCourseIndex();
    return courseId;
}

void rp::createCoinRotater()
{
    al::createSceneObj(cSceneObjId_CoinRotater);
}
