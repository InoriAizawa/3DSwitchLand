#include "Library/Nerve/SaveDataAccessSequenceNrvSaveCompleted.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WindowSave.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowSaveNrvEnd.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "Types.hpp"

bool WindowSave::isEndTiming()
{
    s32 isTiming;
    if (al::isNerve((al::LiveActor*)this, &sWindowSaveNrvEnd) && al::isFirstStep(this)) {
        isTiming = 1;
    } else {
        isTiming = 0;
    }
    return isTiming;
}

void SaveDataAccessSequenceNrvSaveCompleted::execute(al::NerveKeeper* a1)
{
    SaveDataAccessSequence* host = (SaveDataAccessSequence*)a1->mHost;
    bool isFirst = al::isFirstStep((al::IUseNerve*)host);
    if (isFirst) {
        WindowSave* windowSave = host->mWindowSave;
        windowSave->appear();
        al::IUseAudioKeeper* audioUser = host->mIsUseLowerWindow ? (al::IUseAudioKeeper*)(void*)host->mLowerSavingWindow : (al::IUseAudioKeeper*)(void*)host->mUpperSavingWindow;
        if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
        al::startSeByName(audioUser, "SeSySaveCompleted");
    }
    bool isSaveEnd = host->mWindowSave->isEndTiming();
    if (isSaveEnd) {
        al::SimpleLayoutAppearWaitEnd* upperDarkWipe = host->mUpperDarkWipe;
        if (upperDarkWipe->mIsAlive) upperDarkWipe->end();
        al::SimpleLayoutAppearWaitEnd* lowerDarkWipe = host->mLowerDarkWipe;
        if (lowerDarkWipe->mIsAlive) lowerDarkWipe->end();
    }
    if (host->mWindowSave->mIsAlive) return;
    al::setNerve((al::LiveActor*)host, &sSaveDataAccessSequenceNrvWait);
}
