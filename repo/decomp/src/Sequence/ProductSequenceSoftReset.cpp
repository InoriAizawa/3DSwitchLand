#include "Sequence/ProductSequenceSoftReset.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductSequenceNrvLoadPlayer.hpp"
#include "Library/Nerve/ProductSequenceNrvTitle.hpp"
#include "Library/Resource/ResourceSystem.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateEnding.hpp"
#include "Sequence/ProductStateKinopioGameOver.hpp"
#include "Sequence/ProductStateKinopioGameOverParts.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvDestroy.hpp"
#include "Sound/MasterVolumeReset.hpp"
#include "Sound/SoundSystemIsSilent.hpp"
#include "Sound/SoundSystemStop.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void ProductSequence::exeSoftReset()
{
    mSoftResetCounter++;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        clearCurrentScene();
        return;
    }
    if (al::isStep((al::IUseNerve*)this, 1)) {
        mStateTitle->destroyScene();
        mStateOpening->destroyDemoScene();
        mStateCourseSelect->killForSoftReset();
        mStateStage->destroyScene();
        mStateKinopioHouse->killForSoftReset();
        mStateMysteryBox->destroyScene();
        mStateEnding->destroyDemoScene();
        mStateGameOverRoom->killForSoftReset();
        mWipeHolder->tryStartOpenCurtain();
        mNextNerve = NULL;
        rp::cancelSaveDataAccess();
        mStateTitle->killForSoftReset();
        mStateOpening->end();
        mStateCourseSelect->reset();
        mStateStage->killForSoftReset();
        mStateKinopioHouse->reset();
        mStateMysteryBox->forceKill();
        mStateEnding->end();
        rp::killKinopioGameOverScene(mStateGameOverRoom);
        nn::applet::enableSleep(true);
        if (al::isInitializedMiiSystem() && al::isEmptyResourceCategory((const char*)data_003EF534)) mSecondResourceThread->start();
    }
    bool isDone = rp::isSilentMasterVolume();
    if (isDone) {
        isDone = mWipeHolder->isCloseEndSoftReset();
        if (isDone) {
            isDone = mSecondResourceThread->mIsDone;
            if (isDone) {
                mSoftResetCounter = 0;
                mWipeHolder->killSoftReset();
                mWipeHolder->closeEndFadeBlack();
                al::ScreenCaptureExecutor* screenCaptureExecutor = mScreenCaptureExecutor;
                screenCaptureExecutor->mIsDrawUpperMain = false;
                screenCaptureExecutor->mIsDrawUpperSub = false;
                screenCaptureExecutor->mIsDrawLower = false;
                rp::stopAllSound();
                resetMasterVolume();
                if (!rp::isPlayerCharacterLuigi()) {
                    al::setNerve((al::LiveActor*)this, &sProductSequenceNrvTitle);
                    return;
                }
                al::setNerve((al::LiveActor*)this, &sProductSequenceNrvLoadPlayer);
            }
        }
    }
}
