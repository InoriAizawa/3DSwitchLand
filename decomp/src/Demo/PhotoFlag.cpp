#include "Demo/PhotoFlag.hpp"

#include "Demo/DemoEndRollPhoto.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Layout/FileInfo.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Stage/CourseType.hpp"
#include "Types.hpp"

void rp::onPhotoFlag(const char* photoName)
{
    s32 photoIndex = rp::findPhotoIndex(photoName);
    if (photoIndex < 0) return;
    getGameDataHolder()->getCurrentFile()->setPhoto(photoIndex);
}

void DemoSceneObjHolder::end()
{
    for (s32 i = 0; mActorNum > i; i++) {
        DemoSceneObj* actors = mActors[i];
        if (actors) actors->end();
    }
}

bool CourseId::isStage()
{
    return isCourseTypeStage(getCourseType());
}

bool isCourseTypeStage(CourseType type)
{
    return (u32)type > 4 ? 0 : 1;
}
