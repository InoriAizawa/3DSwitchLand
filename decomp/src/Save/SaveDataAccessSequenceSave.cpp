#include "Save/SaveDataAccessSequenceSave.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowSave.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvError.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormat.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormatAppear.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSaveCompleted.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Save/SaveDataLastResultBroken.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SoundName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceLoad.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

// The window stays for at least 25 frames, however fast the saving is.
void SaveDataAccessSequence::exeSave()
{
    bool isFirst = al::isFirstStep((al::IUseNerve*)this);
    if (isFirst) {
        mGameDataHolder->write();
        al::requestWriteSaveData(data_003E2A94, 0x4800, 0x21);
    }
    al::SimpleLayoutAppearWaitEnd* savingWindow = mIsUseLowerWindow ? mLowerSavingWindow : mUpperSavingWindow;
    if (savingWindow->mIsAlive) {
        al::IUseAudioKeeper* audioUser = mIsUseLowerWindow ? (al::IUseAudioKeeper*)(void*)mLowerSavingWindow : (al::IUseAudioKeeper*)(void*)mUpperSavingWindow;
        if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
        al::holdSeByName(audioUser, "SeSyLvSavingData", 2);
    }
    mSaveFrame++;
    bool isDone = al::isSaveDataAccessDone();
    if (!isDone || mSaveFrame <= 0x19) return;
    bool isSuccess = rp::isSaveDataAccessSuccess();
    if (!isSuccess) {
        s32 result = al::getSaveDataLastResult();
        if ((s32)((u32)(result & 0x3FC00) >> 0xA) == 0x11 && (result & 0x3FF) >= 0x154 && (result & 0x3FF) < 0x168) {
            al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvFormatAppear);
            return;
        }
        bool v14 = al::isSaveDataLastResultBroken();
        if (v14) {
            al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvError);
            return;
        }
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
        nn::applet::enableSleep(true);
    } else {
        (mIsUseLowerWindow ? mLowerSavingWindow : mUpperSavingWindow)->end();
        nn::applet::enableSleep(true);
        if (mIsShowCompleted) {
            al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvSaveCompleted);
            return;
        }
        al::SimpleLayoutAppearWaitEnd* upperDarkWipe = mUpperDarkWipe;
        if (upperDarkWipe->mIsAlive) upperDarkWipe->end();
        al::SimpleLayoutAppearWaitEnd* lowerDarkWipe = mLowerDarkWipe;
        if (lowerDarkWipe->mIsAlive) lowerDarkWipe->end();
    }
    al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvWait);
}

// A soft reset takes all windows of the save away.
void rp::cancelSaveDataAccess()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    SaveDataAccessSequence* saveDataAccessSequence = gameDataHolder->mSaveDataAccessSequence;
    al::SimpleLayoutAppearWaitEnd* upperSavingWindow = saveDataAccessSequence->mUpperSavingWindow;
    upperSavingWindow->kill();
    al::SimpleLayoutAppearWaitEnd* lowerSavingWindow = saveDataAccessSequence->mLowerSavingWindow;
    lowerSavingWindow->kill();
    al::SimpleLayoutAppearWaitEnd* upperDarkWipe = saveDataAccessSequence->mUpperDarkWipe;
    upperDarkWipe->kill();
    al::SimpleLayoutAppearWaitEnd* lowerDarkWipe = saveDataAccessSequence->mLowerDarkWipe;
    lowerDarkWipe->kill();
    WindowSave* windowSave = saveDataAccessSequence->mWindowSave;
    windowSave->kill();
    al::setNerve((al::LiveActor*)saveDataAccessSequence, &sSaveDataAccessSequenceNrvWait);
}
