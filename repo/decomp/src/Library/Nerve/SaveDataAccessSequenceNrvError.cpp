#include "Library/Nerve/SaveDataAccessSequenceNrvError.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormatAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void SaveDataAccessSequenceNrvError::execute(al::NerveKeeper* a1)
{
    SaveDataAccessSequence* host = (SaveDataAccessSequence*)a1->mHost;
    rp::showErrorMessage("Save_01");
    host->mIsShowCompleted = true;
    rp::setGuideLineMessage(host->mIsUseLowerWindow ? host->mLowerSavingWindow : host->mUpperSavingWindow, "TxtMessage", "SaveData_Save");
    al::setNerve((al::LiveActor*)host, &sSaveDataAccessSequenceNrvFormatAppear);
}
