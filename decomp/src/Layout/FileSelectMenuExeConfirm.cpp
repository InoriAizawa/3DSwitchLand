#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvDeleteFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Save/GameDataFileClear.hpp"
#include "Save/GameDataHolderRead.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/SaveDataAccess.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

// Asks before a file is copied or erased and then does it.
void FileSelectMenu::exeConfirm()
{
    al::SimpleLayoutAppearWaitEnd* head;
    rp::updateButtonGroup(mFileButtons);
    rp::updateButtonGroup(mInfoButtons);
    WindowConfirm* confirmWindows = mConfirmWindows[(s8)unk2D];
    if (al::isFirstStep(this)) {
        setActive(false, false);
        mFiles[0]->updateStarEffect(false);
        mFiles[1]->updateStarEffect(false);
        mFiles[2]->updateStarEffect(false);
        confirmWindows->appear();
    }
    if (confirmWindows->isDecided()) {
        s32 decidedKind = (s8)unk2D;
        if (decidedKind != 0 && decidedKind != 1) {
            FileSelectFile* deletedFile = mFiles[mFileIndex];
            rp::clearGameDataFile(deletedFile->mFileIndex);
            MetMiiList* metMiiList = getMetMiiList();
            metMiiList->clearFile(deletedFile->mFileIndex);
            rp::startSaveDataSaveNoTime("SaveData_Delete");
            rp::updateSaveDataAccess();
            al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvDeleteFile);
            return;
        }
        FileSelectFile* srcFile = mFiles[mCopySourceIndex];
        FileSelectFile* dstFile = mFiles[mFileIndex];
        rp::copyGameDataFile(srcFile->mFileIndex, dstFile->mFileIndex);
        MetMiiList* metMiiList2 = getMetMiiList();
        metMiiList2->copyFile(srcFile->mFileIndex, dstFile->mFileIndex);
        rp::startSaveDataSaveNoTime("SaveData_Copy");
        rp::updateSaveDataAccess();
        FileSelectFile* files6 = mFiles[mCopySourceIndex];
        files6->mState = cFileSelectFileState_Play;
        files6->updateView();
        mCopySourceIndex = -1;
        al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvDeleteFile);
        return;
    }
    if (!confirmWindows->isCanceled()) return;
    s32 canceledKind = (s8)unk2D;
    if (canceledKind == 0 || canceledKind == 1) {
        FileSelectFile* files2 = mFiles[mCopySourceIndex];
        files2->mState = cFileSelectFileState_Play;
        files2->updateView();
        mCopySourceIndex = -1;
        head = mHeadCopy;
    } else {
        if (canceledKind != 2) goto L79;
        FileSelectFile* files = mFiles[mFileIndex];
        files->mState = cFileSelectFileState_Play;
        files->updateView();
        mFileIndex = -1;
        head = mHeadDelete;
    }
    head->end();
L79:;
    unk2D = -1;
    al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile);
}
