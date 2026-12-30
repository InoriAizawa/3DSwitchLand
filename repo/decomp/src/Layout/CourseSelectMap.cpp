#include "Layout/CourseList.hpp"

#include "Demo/PhotoFlag.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectMenuParts.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectMapNrvAppear.hpp"
#include "Library/Nerve/CourseSelectMapNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseState.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sCourseButtonPaneNames[8];
extern const char* sCourseButtonAnimNames[16];

void CourseSelectMap::updateCourseIcons()
{
    CourseState courseType;
    s32 buttonNum;
    s32 hiddenIndex;
    s32 isReachable;
    s32 courseNumber;
    s32 animIndex;
    bool isRoadOpen;
    ButtonGroup* buttonGroup;
    ButtonBase* button;
    ButtonGroup* buttonGroup2;
    ProductStageStartParam* startParam = mStartParam;
    s32 worldIndex_ = startParam->getWorldIndex();
    s32 courseNum = mStartParam->getCourseNum(worldIndex_);
    if (courseNum < 8) {
        buttonNum = courseNum;
        hiddenIndex = buttonNum;
    }
    if (courseNum >= 8) {
        buttonNum = 8;
    } else {
        do {
            rp::invalidateButton(mButtonGroup, hiddenIndex);
            al::startPaneGroupAnim(this, sCourseButtonPaneNames[hiddenIndex], "Hide", 0);
            hiddenIndex++;
        } while (hiddenIndex < 8);
    }
    s32 firstSerialIndex = mStartParam->calcSerialIndex(worldIndex_, 0);
    for (s32 i = 0; i < buttonNum; i++) {
        s32 serialIndex = i + firstSerialIndex;
        s32 isGetAllMedal = 0;
        calcCourseState(&courseType, serialIndex);
        switch (courseType) {
        case cCourseState_Normal:
            isGetAllMedal = rp::isGetAllCollectCoin(serialIndex);
            animIndex = 0;
            break;
        case cCourseState_NormalOther:
            animIndex = 6;
            break;
        case cCourseState_New:
            animIndex = 2;
            break;
        case cCourseState_NewOther:
            animIndex = 0xE;
            break;
        case cCourseState_Closed:
            animIndex = 4;
            break;
        case cCourseState_Present:
            animIndex = 8;
            break;
        case cCourseState_Used:
            animIndex = 0xC;
            break;
        case cCourseState_Empty:
            animIndex = 0xA;
            break;
        default:
            goto L91;
        }
        isRoadOpen = isPrevRoadOpen(serialIndex);
        buttonGroup = mButtonGroup;
        if (!isRoadOpen) animIndex++;
        button = rp::getButton(buttonGroup, i);
        button->setWaitAnim(sCourseButtonAnimNames[animIndex]);
        isReachable = isCourseReachable(serialIndex);
        buttonGroup2 = mButtonGroup;
        if (isReachable == 0) {
            rp::invalidateButton(buttonGroup2, i);
            al::startPaneGroupAnim(this, sCourseButtonPaneNames[i], "Hide", 0);
        } else {
            rp::validateButton(buttonGroup2, i, true);
            al::startPaneGroupAnim(this, sCourseButtonPaneNames[i], "Show", 0);
        }
        if (animIndex == 0xA || animIndex == 0xB) {
            isReachable = 0;
            rp::getButton(mButtonGroup, i)->invalidateTouch();
        }
        courseNumber = i + 1;
        if (isGetAllMedal == 0) {
            sead::FormatFixedSafeString<32> paneName("PicMedal%d", courseNumber);
            al::hidePane(this, paneName.cstr());
        } else {
            sead::FormatFixedSafeString<32> paneName2("PicMedal%d", courseNumber);
            al::showPane(this, paneName2.cstr());
        }
        mIsCourseReachable[i] = isReachable;
    L91:;
    }
    if (!isNextRoadOpen(courseNum + firstSerialIndex - 1)) {
        al::startPaneGroupAnim(this, "WorldLine", "Wait", 0);
        return;
    }
    al::startPaneGroupAnim(this, "WorldLine", "WorldLine", 0);
}

void CourseSelectMap::setActive(bool isActive)
{
    mIsActive = isActive;
    for (s32 i = 0; i < 8; i++) {
        ButtonBase* buttonBase = rp::getButton(mButtonGroup, i);
        if (!mIsActive || !mIsCourseReachable[i]) {
            buttonBase->invalidateTouch();
        } else {
            buttonBase->validateTouch();
        }
    }
}

void CourseSelectMap::kill()
{
    mButtonGroup->reset();
    al::LayoutActor::kill();
}

void CourseSelectMap::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCourseSelectMapNrvAppear);
    mButtonGroup->startFromFirst();
    updateCourseIcons();
}

CourseSelectMap::CourseSelectMap(const al::LayoutInitInfo& info, ProductStageStartParam* startParam)
    : al::LayoutActor("\203\122\201\133\203\130\221\111\221\360:\203\175\203\142\203\166\203\101\203\103\203\122\203\223" /* コース選択:マップアイコン */)
{
    mDecidedIndex = -1;
    mIsActive = false;
    initNerve(&sCourseSelectMapNrvAppear, 0);
    al::initLayoutActor(this, info, "CourseSelectMap", NULL);
    al::createPaneGroup(this, "WorldLine", 1);
    s32 i = 0;
    do {
        sead::FormatFixedSafeString<16> string("PicPoint%d", i + 1);
        s32 v11 = (s32)((u8*)this + i * 4);
        i++;
        field<f32>(v11, 0x30) = al::getPaneLocalTrans(this, string.mStringTop).v[0];
    } while (i < 8);
    mButtonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    for (s32 j = 0; j < 8; j++) {
        const char* sCourseButtonPaneNames2 = sCourseButtonPaneNames[j];
        rp::addButton(mButtonGroup, this, sCourseButtonPaneNames2, sCourseButtonPaneNames2, j, "CourseSelectMapButton");
        sead::FormatFixedSafeString<32> string2("PicMedal%d", j + 1);
        al::hidePane(this, string2.cstr());
    }
    mStartParam = startParam;
}

bool isCourseReachable(s32 courseIndex)
{
    s32 b1010[2];
    s32 b10[2];
    bool v2;
    bool v6;
    new (b10) CourseId(courseIndex);
    if (!((CourseId*)b10)->isEmpty()) {
        v2 = getGameDataHolder()->getCurrentFile()->isCourseFlagOn(courseIndex, "\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
    } else {
        if (courseIndex == 0) goto L18;
        v2 = isNextRoadOpen(courseIndex - 1);
    }
    if (v2) return true;
L18:;
    if (courseIndex != 0) {
        new (b1010) CourseId(courseIndex - 1);
        if (!((CourseId*)b1010)->isEmpty()) {
            v6 = getGameDataHolder()->getCurrentFile()->isCourseFlagOn(courseIndex - 1, "\216\237\203\130\203\145\201\133\203\127\202\326\202\314\223\271\203\111\201\133\203\166\203\223" /* 次ステージへの道オープン */);
        } else {
            if (courseIndex - 1 == 0) return false;
            v6 = isNextRoadOpen(courseIndex - 2);
        }
        if (v6) return true;
    }
    return false;
}

s32 CourseSelectCursor::calcSerialIndex()
{
    return mStartParam->calcSerialIndex(mCourseId.mWorldIndex, mCourseId.mCourseIndex);
}

s32 ProductStageStartParam::calcSerialIndex(s32 worldIndex, s32 courseIndex)
{
    return rp::getCourseList()->calcSerialIndex(worldIndex, courseIndex);
}

bool rp::isGetAnyStar()
{
    s32 v2;
    if (getGameDataHolder()->getCurrentFile()->calcStarNum() >= 1) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

void* MiiTextureHolder::findTexture(cfl::StoreData* mii, s32 color)
{
    MiiTextureEntry* buffer = find(mii, color);
    if (buffer) buffer = (MiiTextureEntry*)buffer->mTexture->mBuffer;
    return buffer;
}

bool rp::tryGetOtherBestTime(s32 courseIndex, u16* bestTime, cfl::StoreData* mii)
{
    cfl::StoreData otherMii;
    s32 otherBestTime[1];
    field<u16>(otherBestTime, 0x0) = 0;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->tryGetBestTime(courseIndex, (u16*)otherBestTime, &otherMii);
    s32 myBestTime = getGameDataHolder()->getCurrentFile()->getBestTime(courseIndex);
    GameDataFile* currentFile2 = getGameDataHolder()->getCurrentFile();
    cfl::StoreData* myMii = currentFile2->mMii;
    for (s32 i = 0; i < 3; i++) {
        GameDataHolder* gameDataHolder2 = getGameDataHolder();
        if (gameDataHolder2->mFileIndex != i) {
            GameDataFile* file = getGameDataHolder()->getFile(i);
            s32 fileBestTime = file->getBestTime(courseIndex);
            if (fileBestTime != 0 && (fileBestTime != myBestTime || !isEqualMiiData(file->mMii, myMii))) {
                u16 oldBestTime = field<u16>(otherBestTime, 0x0);
                if (oldBestTime == 0 || oldBestTime > (u32)fileBestTime) {
                    field<u16>(otherBestTime, 0x0) = fileBestTime;
                    memcpy(&otherMii, file->mMii, 0x60);
                }
            }
        }
    }
    s32 foundTime = field<u16>(otherBestTime, 0x0);
    if (foundTime != 0) {
        if (bestTime) *bestTime = foundTime;
        if (mii) memcpy(mii, &otherMii, 0x60);
        foundTime = 1;
    }
    return foundTime;
}

void al::showPane(al::LayoutActor* actor, const char* paneName)
{
    al::showPaneRecursive(al::getPane(actor, paneName));
}

F3 al::getPaneLocalTrans(al::LayoutActor* actor, const sead::SafeString& paneName)
{
    sead::Vector3f* vector3f = &al::getPane(actor, paneName)->mTranslate;
    return pack(vector3f->x, vector3f->y, vector3f->z);
}

bool rp::isGetAllCollectCoin(s32 courseIndex)
{
    return getGameDataHolder()->getCurrentFile()->isGetAllCollectCoin(courseIndex);
}

bool GameDataCommon::tryGetBestTime(s32 courseIndex, u16* bestTime, cfl::StoreData* mii)
{
    s32 stageIndex = rp::getCourseList()->calcStageIndex(courseIndex);
    if (stageIndex >= 0) {
        s32 fileBestTime = rp::getBestTimeOfAllFiles(courseIndex, NULL);
        if (fileBestTime != 0) {
            CourseRecordTable* courseRecords = mCourseRecords;
            u16* record = &courseRecords->mTimes[stageIndex];
            u16 recordTime = *record;
            if ((recordTime & ~0x8000) == 0) return false;
            if ((s32)((u32)(recordTime & 0x8000) >> 0xF) != 0) {
                s32 timeLimit = fileBestTime - 0x14;
                if (timeLimit <= 1) timeLimit = 1;
                if (timeLimit > (recordTime & ~0x8000)) {
                    __aeabi_memclr(&courseRecords->mMiis[stageIndex], 0x60);
                    fileBestTime = 0;
                    courseRecords->mTimes[stageIndex] = fileBestTime;
                    return fileBestTime;
                }
                *record = recordTime & ~0x8000;
            }
            if (mii) memcpy(mii, &mCourseRecords->mMiis[stageIndex], 0x60);
            if (bestTime) *bestTime = recordTime & ~0x8000;
            return true;
        }
        return fileBestTime;
    }
    return false;
}

s32 CourseList::calcStageIndex(s32 serialIndex)
{
    s32 restNum = serialIndex;
    s32 stageNum = 0;
    s32 worldIndex = stageNum;
    for (;;) {
        WorldTable* worldTable = mWorldTable;
        if (worldTable->mWorldNum <= worldIndex) break;
        s32 courseIndex = 0;
        WorldEntry* world = worldTable->mWorlds[worldIndex];
        if (world->mCourseNum > 0) {
            for (;;) {
                s32 v3 = restNum;
                restNum--;
                CourseEntry* course = world->mCourses[courseIndex];
                if (v3 <= 0) break;
                bool isStage = isCourseTypeStage(course->mType);
                s32 courseNum = world->mCourseNum;
                if (isStage) stageNum++;
                courseIndex++;
                if (courseNum <= courseIndex) goto L1B;
            }
            return stageNum;
        }
    L1B:;
        worldIndex++;
    }
    return -1;
}

void CourseSelectMapNrvAppear::execute(al::NerveKeeper* a1)
{
    al::setNerve((al::LiveActor*)(CourseSelectMap*)a1->mHost, &sCourseSelectMapNrvWait);
}
