#include "Library/Nerve/FileSelectMenuNrvSelectCopyDst.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Layout/SystemMessagePane.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvBack.hpp"
#include "Library/Nerve/FileSelectMenuNrvCancelCopy.hpp"
#include "Library/Nerve/FileSelectMenuNrvConfirm.hpp"
#include "Library/Nerve/FileSelectMenuNrvDecideFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvDecideNewFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvOpenFileInfo.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvWaitDecidedButton.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void FileSelectMenu::exeSelectFile()
{
    rp::updateButtonGroup(mFileButtons);
    rp::updateButtonGroup(mInfoButtons);
    if (al::isFirstStep(this)) {
        setActive(true, true);
        mFiles[0]->updateStarEffect(true);
        mFiles[1]->updateStarEffect(true);
        mFiles[2]->updateStarEffect(true);
        if (!al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile)) {
            if (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectCopyDst)) {
                mCopySourceIndex = mFileIndex;
                mIsInfoButtonActive = false;
                mFiles[0]->updateInfoButton();
                mFiles[1]->updateInfoButton();
                mFiles[2]->updateInfoButton();
                mFileIndex = -1;
                rp::setPaneSystemMessageByPaneName(this, "TxtInfo", "FileSelectMenu", "Copy");
            }
        } else {
            mFileIndex = -1;
            mIsInfoButtonActive = true;
            mFiles[0]->updateInfoButton();
            mFiles[1]->updateInfoButton();
            mFiles[2]->updateInfoButton();
            rp::setPaneSystemMessageByPaneName(this, "TxtInfo", "FileSelectMenu", "Select");
        }
    }
    s32 i = 0;
    s32 v32 = i;
    for (;;) {
        FileSelectFile* file = mFiles[i];
        if (rp::isButtonDecided(file->mMenu->mInfoButtons, file->mFileIndex + 3)) {
            mFileIndex = i;
            mFileInfo->mFileIndex = i;
            al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvOpenFileInfo);
            return;
        }
        if (rp::isButtonDecided(file->mMenu->mFileButtons, file->mFileIndex)) break;
        i++;
        if (i < 3) continue;
        if (mButtonBack->mIsDecided) {
            if (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile)) {
                mFileIndex = -1;
                al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvBack);
                return;
            }
            if (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectCopyDst)) {
                FileSelectFile* srcFile = mFiles[mCopySourceIndex];
                srcFile->mState = cFileSelectFileState_Play;
                srcFile->updateView();
                mCopySourceIndex = -1;
                al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvCancelCopy);
                mHeadCopy->end();
                unk2D = -1;
                return;
            }
        }
        return;
    }
    mFileIndex = i;
    if (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile)) {
        if (mFiles[i]->mState != cFileSelectFileState_New) {
            al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvDecideFile);
            return;
        }
        al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvDecideNewFile);
        al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyFileMenuSelect");
        return;
    }
    if (mFiles[mFileIndex]->mState != cFileSelectFileState_New) {
        unk2D = 1;
    } else {
        unk2D = v32;
    }
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyFileMenuSelect");
    FileSelectFile* files3 = mFiles[mFileIndex];
    mDecidedButton = rp::getButton(files3->mMenu->mFileButtons, files3->mFileIndex);
    mNextNerve = &sFileSelectMenuNrvConfirm;
    al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvWaitDecidedButton);
}

void FileSelectMenuNrvSelectCopyDst::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeSelectFile();
}
