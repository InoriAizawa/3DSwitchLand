#include "Library/Nerve/SaveDataAccessSequenceNrvFormat.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSave.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Save/SaveDataSequenceFormat.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/Application.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool al::requestFormatSaveData(s32 maxFileNum, s32 maxDirectoryNum)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::SaveDataDirector* saveDataDirector = systemKit->mSaveDataDirector;
    saveDataDirector->mFormatSequence->init(maxFileNum, maxDirectoryNum);
    saveDataDirector->mSequence = saveDataDirector->mFormatSequence;
    saveDataDirector->mResult = al::getInvalidResult();
    saveDataDirector->mThread->start();
    return true;
}

bool al::isSaveDataAccessDone()
{
    return alProjectInterface::getSystemKit()->mSaveDataDirector->isDone();
}

void al::SaveDataSequenceFormat::init(s32 maxFileNum, s32 maxDirectoryNum)
{
    mMaxFileNum = maxFileNum;
    mMaxDirectoryNum = maxDirectoryNum;
}

void SaveDataAccessSequenceNrvFormat::execute(al::NerveKeeper* a1)
{
    SaveDataAccessSequence* host = (SaveDataAccessSequence*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) al::requestFormatSaveData(1, 0);
    host->mSaveFrame++;
    bool v5 = al::isSaveDataAccessDone();
    if (!v5) {
        al::SimpleLayoutAppearWaitEnd* savingWindow = host->mIsUseLowerWindow ? host->mLowerSavingWindow : host->mUpperSavingWindow;
        if (savingWindow->mIsAlive) {
            al::IUseAudioKeeper* iUseAudioKeeper = host->mIsUseLowerWindow ? (al::IUseAudioKeeper*)(void*)host->mLowerSavingWindow : (al::IUseAudioKeeper*)(void*)host->mUpperSavingWindow;
            if (iUseAudioKeeper) iUseAudioKeeper = (al::IUseAudioKeeper*)((u8*)iUseAudioKeeper + 0x4);
            al::holdSeByName(iUseAudioKeeper, "SeSyLvSavingData", 2);
        }
        return;
    }
    bool v8 = rp::isSaveDataAccessSuccess();
    if (v8) {
        al::setNerve((al::LiveActor*)host, &sSaveDataAccessSequenceNrvSave);
        return;
    }
    s32 result = al::getSaveDataLastResult();
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    nn::applet::enableSleep(true);
    al::setNerve((al::LiveActor*)host, &sSaveDataAccessSequenceNrvWait);
}
