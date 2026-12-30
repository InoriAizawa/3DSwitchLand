#include "Library/Nerve/FileSelectMenuNrvFileInfo.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileInfoSelect.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileInfoNrvEnd.hpp"
#include "Library/Nerve/FileInfoNrvWait.hpp"
#include "Library/Nerve/FileSelectMenuNrvConfirm.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectCopyDst.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectMii.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void FileInfo::clearSelect()
{
    mSelect = cFileInfoSelect_None;
}

void FileInfo::setButtonActive(bool isActive)
{
    ButtonGroup* buttonGroup = mButtonGroup;
    if (!isActive) {
        buttonGroup->invalidateButtons();
        return;
    }
    buttonGroup->validateButtons();
}

void FileInfo::end()
{
    al::setNerve((al::LiveActor*)this, &sFileInfoNrvEnd);
}

void FileSelectMenuNrvFileInfo::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (al::isFirstStep(host)) {
        host->setActive(false, true);
        host->mFiles[0]->updateStarEffect(false);
        host->mFiles[1]->updateStarEffect(false);
        host->mFiles[2]->updateStarEffect(false);
        host->mFileInfo->setButtonActive(true);
    }
    FileInfo* fileInfo = host->mFileInfo;
    if (host->mButtonBack->mIsDecided) {
        fileInfo->end();
        al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvSelectFile);
        FileSelectFile* file1 = host->mFiles[0];
        ButtonBase* buttonBase = rp::getButton(file1->mMenu->mInfoButtons, file1->mFileIndex + 3);
        buttonBase->release();
        ButtonBase* buttonBase2 = rp::getButton(file1->mMenu->mFileButtons, file1->mFileIndex);
        buttonBase2->release();
        FileSelectFile* file2 = host->mFiles[1];
        ButtonBase* buttonBase3 = rp::getButton(file2->mMenu->mInfoButtons, file2->mFileIndex + 3);
        buttonBase3->release();
        ButtonBase* buttonBase4 = rp::getButton(file2->mMenu->mFileButtons, file2->mFileIndex);
        buttonBase4->release();
        FileSelectFile* file3 = host->mFiles[2];
        ButtonBase* buttonBase5 = rp::getButton(file3->mMenu->mInfoButtons, file3->mFileIndex + 3);
        buttonBase5->release();
        ButtonBase* buttonBase6 = rp::getButton(file3->mMenu->mFileButtons, file3->mFileIndex);
        buttonBase6->release();
        return;
    }
    FileInfoSelect select = fileInfo->mSelect;
    if (select != cFileInfoSelect_None) {
        if (select == cFileInfoSelect_Copy) {
            host->mIsInfoButtonActive = false;
            host->mFiles[0]->updateInfoButton();
            host->mFiles[1]->updateInfoButton();
            host->mFiles[2]->updateInfoButton();
            FileSelectFile* files = host->mFiles[host->mFileIndex];
            files->mState = cFileSelectFileState_CopySource;
            files->updateView();
            al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvSelectCopyDst);
            al::SimpleLayoutAppearWaitEnd* headCopy = host->mHeadCopy;
            headCopy->appear();
        } else if (!fileInfo->isSelectMii()) {
            if (host->mFileInfo->mSelect != cFileInfoSelect_Erase) return;
            host->mIsInfoButtonActive = false;
            host->mFiles[0]->updateInfoButton();
            host->mFiles[1]->updateInfoButton();
            host->mFiles[2]->updateInfoButton();
            s32 fileIndex = host->mFileInfo->mFileIndex;
            host->mFileIndex = fileIndex;
            FileSelectFile* files2 = host->mFiles[fileIndex];
            files2->mState = cFileSelectFileState_Disable;
            files2->updateView();
            host->unk2D = 2;
            al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvConfirm);
            al::SimpleLayoutAppearWaitEnd* headDelete = host->mHeadDelete;
            headDelete->appear();
        } else {
            al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvSelectMii);
        }
        host->mFileInfo->clearSelect();
        host->mFileInfo->setButtonActive(false);
    }
}

bool FileInfo::isSelectMii()
{
    s32 isSelect;
    if (mSelect == cFileInfoSelect_Mii && al::isNerve((al::LiveActor*)this, &sFileInfoNrvWait)) {
        isSelect = 1;
    } else {
        isSelect = 0;
    }
    return isSelect;
}
