#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::StageBgmInfo::initLineInfos(const char* stageName, s32 scenario, const al::ByamlIter& stageBgmList, const char* stageBgmLabel)
{
    s32 listStageName3[2];
    const char* listStageName2;
    const char* listStageName;
    s32 listScenario;
    s32 stageIter[2];
    al::ByamlIter lineListIter;
    s32 size = ((al::ByamlIter&)stageBgmList).getSize();
    s32 stageIndex = 0;
    if (size > 0) {
        for (;;) {
            listStageName = NULL;
            listScenario = -1;
            new (((al::ByamlIter*)stageIter)) al::ByamlIter();
            ((al::ByamlIter&)stageBgmList).tryGetIterByIndex(((al::ByamlIter*)stageIter), stageIndex);
            ((al::ByamlIter*)stageIter)->tryGetStringByKey(&listStageName, "StageName");
            if (al::isEqualString(listStageName, stageName) && (!((al::ByamlIter*)stageIter)->tryGetIntByKey(&listScenario, "Scenario") || listScenario == scenario)) break;
            stageIndex++;
            if (stageIndex >= size) goto L32;
        }
        ((al::ByamlIter*)stageIter)->tryGetIterByKey(&lineListIter, "LineList");
    }
L32:;
    al::ByamlIter defaultLineListIter;
    s32 i = 0;
    if (size > 0) {
        for (;;) {
            listStageName2 = NULL;
            new (((al::ByamlIter*)listStageName3)) al::ByamlIter();
            ((al::ByamlIter&)stageBgmList).tryGetIterByIndex(((al::ByamlIter*)listStageName3), i);
            ((al::ByamlIter*)listStageName3)->tryGetStringByKey(&listStageName2, "StageName");
            if (al::isEqualString(listStageName2, "Default")) break;
            i++;
            if (i >= size) goto L52;
        }
        ((al::ByamlIter*)listStageName3)->tryGetIterByKey(&defaultLineListIter, "LineList");
    }
L52:;
    if (!lineListIter.isValid()) {
        if (!stageBgmLabel) {
            mStageLine = createLineInfo(defaultLineListIter, "LineStageWithDefault", NULL);
        } else {
            mStageLine = createLineInfo(defaultLineListIter, "LineStage", stageBgmLabel);
        }
        mMiniGameLine = createLineInfo(defaultLineListIter, "LineMiniGame", NULL);
        mStarLine = createLineInfo(defaultLineListIter, "LineStar", NULL);
        mFanfareLine = createLineInfo(defaultLineListIter, "LineFanfare", NULL);
    } else {
        mStageLine = createLineInfo(lineListIter, "LineStage", stageBgmLabel);
        mMiniGameLine = createLineInfo(lineListIter, "LineMiniGame", NULL);
        mStarLine = createLineInfo(lineListIter, "LineStar", NULL);
        mFanfareLine = createLineInfo(lineListIter, "LineFanfare", NULL);
        al::BgmLineInfo* bgmLineInfo = createLineInfo(lineListIter, "LineNoteObj", NULL);
        al::BgmLineInfo* stageLine = mStageLine;
        mNoteObjLine = bgmLineInfo;
        if (!stageLine) mStageLine = createLineInfo(defaultLineListIter, "LineStage", stageBgmLabel);
        if (!mMiniGameLine) mMiniGameLine = createLineInfo(defaultLineListIter, "LineMiniGame", NULL);
        if (!mStarLine) mStarLine = createLineInfo(defaultLineListIter, "LineStar", NULL);
        if (!mFanfareLine) mFanfareLine = createLineInfo(defaultLineListIter, "LineFanfare", NULL);
        if (mNoteObjLine) return;
    }
    mNoteObjLine = createLineInfo(defaultLineListIter, "LineNoteObj", NULL);
}
