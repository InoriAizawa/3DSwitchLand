#include "Save/SaveDataAccess.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormatAppear.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvWait.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void rp::startSaveDataFormat()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mSaveDataAccessSequence->startFormat();
}

void SaveDataAccessSequence::startFormat()
{
    nn::applet::disableSleep(false);
    mIsShowCompleted = false;
    mIsUseLowerWindow = true;
    rp::setGuideLineMessage(mLowerSavingWindow, "TxtMessage", "SaveData_Delete");
    al::setNerve((al::LiveActor*)this, &sSaveDataAccessSequenceNrvFormatAppear);
}

bool rp::updateSaveDataAccess()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    SaveDataAccessSequence* saveDataAccessSequence = gameDataHolder->mSaveDataAccessSequence;
    saveDataAccessSequence->updateNerve();
    return al::isNerve((al::LiveActor*)saveDataAccessSequence, &sSaveDataAccessSequenceNrvWait);
}
