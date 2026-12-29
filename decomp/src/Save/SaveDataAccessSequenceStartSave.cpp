#include "Save/SaveDataAccessSequenceStartSave.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSaveAppear.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void rp::startSaveDataSave(const char* messageLabel, bool isUseLowerWindow)
{
    getGameDataHolder()->getCurrentFile()->mSaveTime.setNow();
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mSaveDataAccessSequence->startSave(messageLabel, false, isUseLowerWindow);
}

void SaveDataAccessSequence::startSave(const char* messageLabel, bool isShowCompleted, bool isUseLowerWindow)
{
    nn::applet::disableSleep(false);
    mIsShowCompleted = isShowCompleted;
    mIsUseLowerWindow = isUseLowerWindow;
    rp::setGuideLineMessage(isUseLowerWindow ? mLowerSavingWindow : mUpperSavingWindow, "TxtMessage", messageLabel);
    al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvSaveAppear);
}
