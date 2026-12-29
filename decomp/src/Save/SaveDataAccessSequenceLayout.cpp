#include "Save/SaveDataAccessSequenceLayout.hpp"

#include "Layout/WindowSave.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"

// Whether the saving message or one of the curtains around it is still on the screen.
bool isAliveSaveDataAccessLayout()
{
    bool isAlive;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    SaveDataAccessSequence* saveDataAccessSequence = gameDataHolder->mSaveDataAccessSequence;
    if (!saveDataAccessSequence->mLowerSavingWindow->mIsAlive && !saveDataAccessSequence->mUpperSavingWindow->mIsAlive && !saveDataAccessSequence->mUpperDarkWipe->mIsAlive && !saveDataAccessSequence->mLowerDarkWipe->mIsAlive) {
        isAlive = saveDataAccessSequence->mWindowSave->mIsAlive;
        if (!isAlive) return isAlive;
    }
    isAlive = true;
    return isAlive;
}
