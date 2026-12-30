#include "Save/GameDataFileStarNum.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Cfl/MiiIconBase.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/MiiIconStoreData.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Raw.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MiiIconDrawer::drawStoreData(cfl::StoreData* mii, MiiTexture* texture, s32 expression)
{
    MiiIcon miiIcon;
    new (&miiIcon) MiiIconStoreData(mii, texture, expression);
    miiIcon.MiiIcon::load();
    draw(&miiIcon, texture);
}

al::MiiSystem* getMiiSystem()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMiiSystem;
}

bool isAssistBlockUnused()
{
    return getGameDataHolder()->getCurrentFile()->isAssistBlockUnused();
}

bool GameDataFile::isAssistBlockUnused()
{
    return mFlags->isOn("\202\250\217\225\202\257\203\165\203\215\203\142\203\116\217\157\214\273" /* お助けブロック出現 */) ^ 1;
}

s32 calcStarNum()
{
    return getGameDataHolder()->getCurrentFile()->calcStarNum();
}

s32 GameDataFile::calcStarNum()
{
    s32 courseId[5];
    s32 coinCourseId[2];
    s32 starNum;
    GameDataCourse* courses2;
    GameDataCourse* courses3;
    s32 isAllGoalTop = 1;
    s32 isAllCleared = 1;
    s32 isAllClearedByBoth = 1;
    s32 isAllCollectCoinGot = 1;
    field<s32>(courseId, 0x10) = mFlags->isOn("\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117" /* ノーマルエンディング */);
    s32 isCompleteEnding = mFlags->isOn("\203\122\203\223\203\166\203\212\201\133\203\147\203\107\203\223\203\146\203\102\203\223\203\117" /* コンプリートエンディング */);
    for (s32 i = 0; mCourseNum > i; i++) {
        new (courseId) CourseId(i);
        bool isStage = ((CourseId*)courseId)->isStage();
        if (isStage && !((CourseId*)courseId)->isChampionship()) {
            bool isSpecialWorld = ((CourseId*)courseId)->isSpecialWorld();
            if (!isSpecialWorld) {
                GameDataCourse* gameDataCourse = (u32)mCourseNum > (u32)i ? &mCourses[i] : mCourses;
                if (gameDataCourse->mState != 2) isAllCleared = 0;
            }
            s32 v12 = i;
            new (coinCourseId) CourseId(i);
            s32 collectCoinNum = 0;
            s32 coinIndex = collectCoinNum;
            do {
                sead::FormatFixedSafeString<32> flagName("\203\122\203\214\203\116\203\147\203\122\203\103\203\223\216\346\223\276\215\317[%d]" /* コレクトコイン取得済[%d] */, coinIndex);
                const char* p2 = flagName.cstr();
                GameDataCourse* courses = mCourses;
                if ((u32)mCourseNum > (u32)v12) courses = &courses[v12];
                bool isGot = courses->mFlags->isOn(p2);
                if (isGot) collectCoinNum++;
                coinIndex++;
            } while (coinIndex < 3);
            if (collectCoinNum < 3) isAllCollectCoinGot = 0;
            s32 courseNum = mCourseNum;
            if ((u32)courseNum > (u32)i) {
                courses2 = mCourses;
                courses3 = &courses2[i];
            } else {
                courses3 = mCourses;
            }
            s8 goalHeightRate = courses3->mGoalHeightRate;
            if (goalHeightRate < 0 || goalHeightRate < 0x64) isAllGoalTop = 0;
            s32 v17 = i;
            if ((u32)courseNum > (u32)v17) courses2 = mCourses;
            bool isMarioCleared = (((u32)courseNum <= (u32)v17 ? mCourses : &courses2[i])->mFlags)->isOn("\203\175\203\212\203\111\203\116\203\212\203\101" /* マリオクリア */);
            if (isMarioCleared) {
                bool isLuigiCleared = (((u32)mCourseNum > (u32)i ? &mCourses[i] : mCourses)->mFlags)->isOn("\203\213\203\103\201\133\203\127\203\116\203\212\203\101" /* ルイージクリア */);
                if (isLuigiCleared) goto L6F;
            }
            isAllClearedByBoth = 0;
        }
    L6F:;
    }
    s32 isAllComplete = isCompleteEnding & isAllCollectCoinGot;
    if ((isAllComplete & isAllGoalTop & isAllClearedByBoth) != 0) {
        starNum = 5;
    } else if (isAllComplete != 0) {
        starNum = 4;
    } else if (isCompleteEnding != 0) {
        starNum = 3;
    } else if (isAllCleared != 0) {
        starNum = 2;
    } else {
        starNum = field<s32>(courseId, 0x10);
        if (starNum != 0) starNum = 1;
    }
    return starNum;
}

CourseId::CourseId(s32 serialIndex)
{
    mWorldIndex = 0;
    mCourseIndex = 0;
    rp::getCourseList()->findWorldAndCourse(&mWorldIndex, &mCourseIndex, serialIndex);
}

void FileSelectFile::updateInfoButton()
{
    FileSelectMenu* menu = mMenu;
    bool v = mIsEnableInfo;
    s32 v2 = 0;
    s32 fileIndex = mFileIndex;
    ButtonGroup* infoButtons = menu->mInfoButtons;
    if (v != v2) {
        v = menu->mIsInfoButtonActive;
        v2 = 0;
    }
    if (v == v2) {
        rp::disableButton(infoButtons, fileIndex + 3);
        rp::invalidateButton(mMenu->mInfoButtons, mFileIndex + 3);
        return;
    }
    rp::enableButton(infoButtons, fileIndex + 3);
    rp::validateButton(mMenu->mInfoButtons, mFileIndex + 3, false);
}

void ButtonBase::setWaitAnim(const char* animName)
{
    mWaitAnimName = animName;
    if (!((ButtonBase_14&)*this).isWait()) return;
    ButtonPaneAnim* anim = mAnim;
    anim->start(mWaitAnimName, 0);
}

ButtonBase* rp::getButton(ButtonGroup* group, s32 id)
{
    ButtonGroupEntry* buttonGroupEntry = group->findEntry(id);
    return buttonGroupEntry->mButton;
}
