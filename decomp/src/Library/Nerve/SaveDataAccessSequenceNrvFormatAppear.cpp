#include "Library/Nerve/SaveDataAccessSequenceNrvFormatAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvFormat.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/SaveDataAccessSequence.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void SaveDataAccessSequenceNrvFormatAppear::execute(al::NerveKeeper* a1)
{
    SaveDataAccessSequence* host = (SaveDataAccessSequence*)a1->mHost;
    bool isFirstStep = al::isFirstStep((al::IUseNerve*)host);
    if (isFirstStep) {
        bool isUseLowerWindow = host->mIsUseLowerWindow;
        al::SimpleLayoutAppearWaitEnd* window = isUseLowerWindow ? host->mLowerSavingWindow : host->mUpperSavingWindow;
        if (!window->mIsAlive) {
            al::SimpleLayoutAppearWaitEnd* window2 = isUseLowerWindow ? host->mLowerSavingWindow : host->mUpperSavingWindow;
            window2->appear();
            if (!host->mIsUseLowerWindow) {
                al::SimpleLayoutAppearWaitEnd* lowerDarkWipe = host->mLowerDarkWipe;
                lowerDarkWipe->appear();
            } else {
                al::SimpleLayoutAppearWaitEnd* upperDarkWipe = host->mUpperDarkWipe;
                upperDarkWipe->appear();
            }
            host->mSaveFrame = 0;
        }
    }
    bool isWait = (host->mIsUseLowerWindow ? host->mLowerSavingWindow : host->mUpperSavingWindow)->isWait();
    if (!isWait) return;
    al::setNerve((al::LiveActor*)host, &sSaveDataAccessSequenceNrvFormat);
}
