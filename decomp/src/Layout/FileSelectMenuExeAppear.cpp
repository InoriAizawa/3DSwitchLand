#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileState.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Layout/FileSelectStarCounter.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void FileSelectMenu::exeAppear()
{
    if (al::isFirstStep(this)) {
        al::startPaneGroupAnim(this, "InOut", "Appear", 0);
        ButtonBack* buttonBack = mButtonBack;
        buttonBack->appear();
        mButtonBack->setActive(false);
        mIsInfoButtonActive = true;
        FileSelectFile* files = mFiles[0];
        if (!files->mGameDataFile->isEmpty()) {
            files->mState = cFileSelectFileState_Play;
            files->updateView();
        } else {
            files->mState = cFileSelectFileState_New;
            files->updateView();
        }
        files->updateMiiTexture();
        FileSelectFile* files2 = mFiles[1];
        if (!files2->mGameDataFile->isEmpty()) {
            files2->mState = cFileSelectFileState_Play;
            files2->updateView();
        } else {
            files2->mState = cFileSelectFileState_New;
            files2->updateView();
        }
        files2->updateMiiTexture();
        FileSelectFile* files3 = mFiles[2];
        if (!files3->mGameDataFile->isEmpty()) {
            files3->mState = cFileSelectFileState_Play;
            files3->updateView();
        } else {
            files3->mState = cFileSelectFileState_New;
            files3->updateView();
        }
        files3->updateMiiTexture();
        rp::updateButtonGroup(mFileButtons);
        rp::updateButtonGroup(mInfoButtons);
        mFiles[0]->updateStarEffect(true);
        mFiles[1]->updateStarEffect(true);
        mFiles[2]->updateStarEffect(true);
    }
    if (!al::isPaneGroupAnimEnd(this, "InOut", 0)) return;
    mFileButtons->start();
    al::setNerve((al::LiveActor*)this, &sFileSelectMenuNrvSelectFile);
}
