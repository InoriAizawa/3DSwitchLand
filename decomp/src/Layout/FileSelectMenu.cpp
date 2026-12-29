#include "Layout/FileSelectMenuParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/FileSelectMenuNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern const char* data_003F1948;
extern const char* data_003F194C;
extern const char* data_003F1950;
extern const char* data_003F1954;
extern const char* data_003F1958;

void FileSelectMenu::kill()
{
    mFileButtons->kill();
    mInfoButtons->kill();
    al::LayoutActor::kill();
}

void FileSelectMenu::appear()
{
    cfl::StoreData officialMii;
    cfl::CreateID createID;
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvAppear);
    s32 lastSavedIndex = rp::findLastSavedFileIndex();
    if (lastSavedIndex >= 0) mFileButtons->select(lastSavedIndex);
    FileSelectFile* files = mFiles[0];
    if (!files->mGameDataFile->isEmpty()) {
        cfl::StoreData* mii = files->mGameDataFile->mMii;
        if (tryGetMiiCreateID(&createID, mii) && tryGetOfficialMii(&officialMii, &createID) && !isEqualMiiData(&officialMii, mii)) files->mGameDataFile->setMii(&officialMii);
    }
    FileSelectFile* files2 = mFiles[1];
    if (!files2->mGameDataFile->isEmpty()) {
        cfl::StoreData* mii2 = files2->mGameDataFile->mMii;
        if (tryGetMiiCreateID(&createID, mii2) && tryGetOfficialMii(&officialMii, &createID) && !isEqualMiiData(&officialMii, mii2)) files2->mGameDataFile->setMii(&officialMii);
    }
    FileSelectFile* files3 = mFiles[2];
    if (!files3->mGameDataFile->isEmpty()) {
        cfl::StoreData* mii3 = files3->mGameDataFile->mMii;
        if (tryGetMiiCreateID(&createID, mii3) && tryGetOfficialMii(&officialMii, &createID) && !isEqualMiiData(&officialMii, mii3)) files3->mGameDataFile->setMii(&officialMii);
    }
}

void FileSelectMenuNrvAppear::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeAppear();
}

FileSelectMenu::FileSelectMenu(al::LayoutInitInfo* info)
    : al::LayoutActor("\203\164\203\100\203\103\203\213\221\111\221\360" /* ファイル選択 */)
{
    unk2D = -1;
    mFileIndex = -1;
    mCopySourceIndex = -1;
    mFileButtons = NULL;
    mInfoButtons = NULL;
    mNextResultWindow = NULL;
    mNextNerve = NULL;
    mDecidedButton = NULL;
    mWaitStep = 0;
    mIsInfoButtonActive = true;
    mIsActive = true;
    initNerve(&sFileSelectMenuNrvAppear, 0);
    al::initLayoutActor(this, *info, "FileSelect", NULL);
    FileInfo* infoLayout = new FileInfo(*info, this);
    mFileInfo = infoLayout;
    vcall<void>(infoLayout, 0x8);
    ButtonBack* backButton = new ButtonBack(info);
    mButtonBack = backButton;
    vcall<void>(backButton, 0x8);
    mConfirmWindows[0] = rp::createWindowFileCopy(info);
    mConfirmWindows[1] = rp::createWindowFileReplace(info);
    mConfirmWindows[2] = rp::createWindowFileRemove(info);
    mResultWindows[0] = rp::createWindowFileCopyResult(info);
    mResultWindows[1] = rp::createWindowFileReplaceResult(info);
    mResultWindows[2] = rp::createWindowFileRemoveResult(info);
    mNoMyMiiWindow = rp::createWindowNotCreatedMyMii(info);
    mCreatedWindow = rp::createWindowFileCreateResult(info);
    al::SimpleLayoutAppearWaitEnd* headCopy = new al::SimpleLayoutAppearWaitEnd("Top:COPY", "HeadCopy", *info, NULL);
    mHeadCopy = headCopy;
    vcall<void>(headCopy, 0x8);
    al::SimpleLayoutAppearWaitEnd* headDelete = new al::SimpleLayoutAppearWaitEnd("Top:DELETE", "HeadDelete", *info, NULL);
    mHeadDelete = headDelete;
    vcall<void>(headDelete, 0x8);
    al::createPaneGroup(this, "InOut", 1);
    ButtonGroup* buttonGroup = rp::createButtonGroupUseCursor(*info);
    mFileButtons = buttonGroup;
    rp::addButton(buttonGroup, this, sFileButtonPaneNames[0], "File1", 0, "FileSelectMenuButton");
    rp::addButton(mFileButtons, this, data_003F1948, "File2", 1, "FileSelectMenuButton");
    rp::addButton(mFileButtons, this, data_003F194C, "File3", 2, "FileSelectMenuButton");
    ButtonGroup* buttonGroup2 = rp::createButtonGroup(info);
    mInfoButtons = buttonGroup2;
    rp::addButton(buttonGroup2, this, data_003F1950, "Info1", 3, "FileSelectMenuInfoButton");
    rp::addButton(mInfoButtons, this, data_003F1954, "Info2", 4, "FileSelectMenuInfoButton");
    rp::addButton(mInfoButtons, this, data_003F1958, "Info3", 5, "FileSelectMenuInfoButton");
    void* file1 = operator new(0x1C);
    if (file1) {
        field<s32>(file1, 0x0) = 0;
        field<s32>(file1, 0x8) = 0;
        field<u8>(file1, 0xC) = 0;
        field<u8>(file1, 0xD) = 1;
        field<u8>(file1, 0xE) = 0;
        field<u8>(file1, 0xF) = 0;
        field<s32>(file1, 0x10) = 0;
        void* p8 = file1;
        field<s32>(file1, 0x14) = 0;
        field<s32>(file1, 0x4) = (s32)this;
        field<s32>(file1, 0x18) = 0;
        field<s32>(p8, 0x0) = (s32)rp::getGameDataFile(0);
        file1 = p8;
        field<s32>(p8, 0x18) = (s32)createMiiTexture(64, 64, 2, (s32)(s32)0xFF00C8FF);
    }
    mFiles[0] = (FileSelectFile*)file1;
    void* file2 = operator new(0x1C);
    if (file2) {
        field<s32>(file2, 0x0) = 0;
        field<u8>(file2, 0xC) = 0;
        field<u8>(file2, 0xD) = 1;
        field<u8>(file2, 0xE) = 0;
        field<u8>(file2, 0xF) = 0;
        field<s32>(file2, 0x10) = 0;
        void* p10 = file2;
        field<s32>(file2, 0x14) = 0;
        field<s32>(file2, 0x4) = (s32)this;
        field<s32>(file2, 0x8) = 1;
        field<s32>(file2, 0x18) = 0;
        field<s32>(p10, 0x0) = (s32)rp::getGameDataFile(1);
        file2 = p10;
        field<s32>(p10, 0x18) = (s32)createMiiTexture(64, 64, 2, (s32)(s32)0xFF00C8FF);
    }
    mFiles[1] = (FileSelectFile*)file2;
    void* file3 = operator new(0x1C);
    if (file3) {
        void* p12 = file3;
        field<s32>(file3, 0x0) = 0;
        field<u8>(file3, 0xC) = 0;
        field<u8>(file3, 0xD) = 1;
        field<u8>(file3, 0xE) = 0;
        field<u8>(file3, 0xF) = 0;
        field<s32>(file3, 0x10) = 0;
        field<s32>(file3, 0x14) = 0;
        field<s32>(file3, 0x4) = (s32)this;
        field<s32>(file3, 0x8) = 2;
        field<s32>(file3, 0x18) = 0;
        field<s32>(p12, 0x0) = (s32)rp::getGameDataFile(2);
        file3 = p12;
        field<s32>(p12, 0x18) = (s32)createMiiTexture(64, 64, 2, (s32)(s32)0xFF00C8FF);
    }
    mFiles[2] = (FileSelectFile*)file3;
}

FileSelectMenu::~FileSelectMenu()
{

}

MiiTexture* createMiiTexture(s32 width, s32 height, s32 format, u32 backgroundColor)
{
    return new MiiTexture(width, height, format, backgroundColor);
}

bool isEqualMiiData(cfl::StoreData* a, cfl::StoreData* b)
{
    s32 offset = 0;
    while (field<u8>(a, offset) == field<u8>(b, offset) && field<u8>(a, offset + 0x1) == field<u8>(b, offset + 0x1)) {
        offset += 2;
        if (offset >= 0x60) return true;
    }
    return false;
}

bool tryGetOfficialMii(cfl::StoreData* mii, cfl::CreateID* createId)
{
    u16 officialIndex;
    s32 isFound;
    if (cfl::findOfficialMii(&officialIndex, createId) == 1 && cfl::getStoreData(mii, cCflDataSource_Official, officialIndex) == cCflResult_Success) {
        isFound = 1;
    } else {
        isFound = 0;
    }
    return isFound;
}

bool tryGetMiiCreateID(cfl::CreateID* createId, cfl::StoreData* mii)
{
    cfl::AdditionalInfo additionalInfo;
    s32 isValid;
    if (cfl::getAdditionalInfo(&additionalInfo, cCflDataSource_StoreDataOfficial, mii, 0, false) != cCflResult_Success) {
        isValid = 0;
    } else {
        field<s32>(createId, 0x0) = field<s32>(&additionalInfo, 0x2C);
        field<s32>(createId, 0x4) = field<s32>(&additionalInfo, 0x30);
        createId->mValue[4] = additionalInfo.mCreateID.mValue[4];
        isValid = 1;
    }
    return isValid;
}

void ButtonGroup::select(s32 id)
{
    mSelectedId = id;
    ButtonGroupEntry* buttonGroupEntry = findEntry(id);
    buttonGroupEntry->mButton->validateTouch();
    mIsCursorDisabled = false;
    moveCursor(mSelectedId, 0);
}

s32 rp::findLastSavedFileIndex()
{
    sead::DateTime now;
    s32 isFoundPast = 0;
    s32 lastIndex = -1;
    field<s32>(&now, 0x0) = isFoundPast;
    field<s32>(&now, 0x4) = isFoundPast;
    s32 lastDateLow = 0;
    s32 lastDateHigh = 0;
    now.setNow();
    for (s32 i = 0; i < 3; i++) {
        if (!getGameDataHolder()->getFile(i)->isEmpty()) {
            GameDataFile* file2 = getGameDataHolder()->getFile(i);
            s32 dateLow = field<s32>(file2, 0x28);
            s32 dateHigh = field<s32>(file2, 0x2C);
            s32 nowHigh = field<s32>(&now, 0x4);
            s32 nowLow = field<s32>(&now, 0x0);
            if ((s32)((join(dateHigh, 0) + join(~nowHigh, 0) + join(((u32)dateLow >= (u32)nowLow), 0)) >> 32) != 0) {
                if (isFoundPast != 0) goto L38;
            } else if (isFoundPast == 0) {
                lastIndex = i;
                isFoundPast = 1;
                lastDateHigh = dateHigh;
                lastDateLow = dateLow;
                goto L38;
            }
            if (lastIndex == -1 || (s32)((join(lastDateHigh, 0) + join(~dateHigh, 0) + join(((u32)lastDateLow >= (u32)dateLow), 0)) >> 32) == 0) {
                lastIndex = i;
                lastDateHigh = dateHigh;
                lastDateLow = dateLow;
            }
        }
    L38:;
    }
    return lastIndex;
}

WindowConfirm* rp::createWindowFileCopy(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\122\203\163\201\133\202\265\202\334\202\267\202\251" /* 確認ウインドウ:コピーしますか */, "FileCopy", *info);
}

WindowConfirm* rp::createWindowFileRemove(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\164\203\100\203\103\203\213\202\360\217\301\202\265\202\334\202\267\202\251" /* 確認ウインドウ:ファイルを消しますか */, "FileRemove", *info);
}

WindowConfirm* rp::createWindowFileReplace(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\122\203\163\201\133\202\265\202\304\222\165\202\253\212\267\202\246\202\334\202\267\202\251" /* 確認ウインドウ:コピーして置き換えますか */, "FileReplace", *info);
}

WindowConfirmSingle* rp::createWindowFileCopyResult(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\122\203\163\201\133\202\265\202\334\202\265\202\275" /* 確認ウインドウ:コピーしました */, "FileCopyResult", *info);
}

WindowConfirmSingle* rp::createWindowFileCreateResult(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\164\203\100\203\103\203\213\202\360\215\354\220\254\202\265\202\334\202\265\202\275" /* 確認ウインドウ:ファイルを作成しました */, "FileCreateResult", *info);
}

WindowConfirmSingle* rp::createWindowFileRemoveResult(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\164\203\100\203\103\203\213\202\360\217\301\202\265\202\334\202\265\202\275" /* 確認ウインドウ:ファイルを消しました */, "FileRemoveResult", *info);
}

WindowConfirmSingle* rp::createWindowFileReplaceResult(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\203\122\203\163\201\133\202\265\202\304\222\165\202\253\212\267\202\246\202\334\202\265\202\275" /* 確認ウインドウ:コピーして置き換えました */, "FileReplaceResult", *info);
}

WindowConfirmSingle* rp::createWindowNotCreatedMyMii(al::LayoutInitInfo* info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:MyMii\226\242\215\354\220\254" /* 確認ウインドウ:MyMii未作成 */, "NotCreatedMyMii", *info);
}
