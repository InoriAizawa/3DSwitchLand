#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvCloseHead.hpp"
#include "Library/Nerve/FileSelectMenuNrvMessageWindow.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Save/SaveDataAccess.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

// The file's picture is replaced: by the copy, or by an empty file.
void FileSelectMenu::exeRenewFile()
{
    FileSelectMenuNrvMessageWindow* nextNerve;
    rp::updateSaveDataAccess();
    if (al::isFirstStep(this)) {
        setActive(false, false);
        s32 confirmKind = (s8)unk2D;
        s32 v7 = confirmKind;
        s32 v8 = 0;
        if (v7 != v8) {
            v7 = confirmKind;
            v8 = 1;
        }
        s32 fileIndex = mFileIndex;
        if (v7 == v8) {
            FileSelectFile* files = mFiles[fileIndex];
            files->mState = cFileSelectFileState_CopyOverPlay;
            files->updateView();
            mFiles[mFileIndex]->updateMiiTexture();
        } else {
            FileSelectFile* files2 = mFiles[fileIndex];
            files2->mState = cFileSelectFileState_CopyOverNew;
            files2->updateView();
        }
        mLayoutKeeper->calcAnim();
        mFiles[0]->updateStarEffect(true);
        mFiles[1]->updateStarEffect(true);
        mFiles[2]->updateStarEffect(true);
    }
    if (!al::isPaneGroupAnimEnd(this, sFileButtonPaneNames[mFileIndex], 0)) return;
    s32 v24 = (s8)unk2D;
    s32 v25 = v24;
    s32 v26 = 0;
    if (v25 != v26) {
        v25 = v24;
        v26 = 1;
    }
    s32 fileIndex2 = mFileIndex;
    if (v25 == v26) {
        FileSelectFile* files3 = mFiles[fileIndex2];
        files3->mState = cFileSelectFileState_Play;
        files3->updateView();
        WindowConfirmSingle* resultWindows = mResultWindows[(s8)unk2D];
        mNextNerve = &sFileSelectMenuNrvCloseHead;
        nextNerve = &sFileSelectMenuNrvMessageWindow;
        mNextResultWindow = resultWindows;
    } else {
        FileSelectFile* files4 = mFiles[fileIndex2];
        files4->mState = cFileSelectFileState_New;
        files4->updateView();
        nextNerve = (FileSelectMenuNrvMessageWindow*)&sFileSelectMenuNrvCloseHead;
    }
    al::setNerve((al::LiveActor*)this, nextNerve);
    mFileIndex = -1;
    ButtonBack* buttonBack = mButtonBack;
    buttonBack->appear();
}
