#include "Layout/CourseSelectLayoutUpdate.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectBG.hpp"
#include "Layout/CourseSelectBGExeWait.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectBGNrvBestTime.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void CourseSelectLayout::update(CourseSelectPlayer* player)
{
    cfl::StoreData storeData;
    s32 courseId[2];
    s32 nearestIndex;
    f32 distance;
    MiiTextureHolder* textureHolder;
    mMarioCursor->update(player);
    CourseSelectBG* courseSelectBG = mBG;
    player->calcNearestCourse(&nearestIndex, &distance);
    s32 nearestIndex2 = nearestIndex;
    if ((u32)nearestIndex2 < 8) {
        if (courseSelectBG->mCourseIndex != nearestIndex2) {
            courseSelectBG->mCourseIndex = nearestIndex2;
            ProductStageStartParam* startParam = courseSelectBG->mStartParam;
            s32 worldIndex = startParam->getWorldIndex();
            s32 courseIndex = courseSelectBG->mCourseIndex;
            field<s32>(courseId, 0x0) = worldIndex;
            field<s32>(courseId, 0x4) = courseIndex;
            if (!((CourseId*)courseId)->isStage()) goto L4F;
            s32 serialIndex = ((CourseId*)courseId)->calcSerialIndex();
            al::showPane(courseSelectBG, "BestTime");
            courseSelectBG->mBestTime = rp::getCurrentBestTime(serialIndex);
            courseSelectBG->mRivalTime = 0;
            courseSelectBG->mRivalMiiTexture = 0;
            if (rp::tryGetOtherBestTime(serialIndex, &courseSelectBG->mRivalTime, &storeData)) {
                if (!getMiiSystem()) {
                    textureHolder = NULL;
                } else {
                    al::MiiSystem* miiSystem = getMiiSystem();
                    textureHolder = miiSystem->mTextureHolder;
                }
                void* rivalTexture = textureHolder->findTexture(&storeData, courseSelectBG->mMiiColor);
                courseSelectBG->mRivalMiiTexture = (s32)rivalTexture;
                if (rivalTexture) courseSelectBG->mRivalMiiTexture = nngxGetPhysicalAddr(rivalTexture);
            }
            if (courseSelectBG->mBestTime == 0 || !rp::isGetAnyStar()) goto L4F;
            al::setNerve((al::LiveActor*)courseSelectBG, &sCourseSelectBGNrvBestTime);
        }
        return;
    }
L4F:;
    al::setNerve((al::LiveActor*)courseSelectBG, &sCourseSelectBGNrvWait);
}
