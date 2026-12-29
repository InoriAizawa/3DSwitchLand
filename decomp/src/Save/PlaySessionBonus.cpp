#include "Save/PlaySessionBonus.hpp"

#include "Layout/CounterTimeLimit.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterTimeLimitNrvTimeUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/StaticInitializersTaskThread.hpp"

MysteryBoxData* rp::getMysteryBoxData()
{
    PlaySession* playSession = getPlaySession();
    return playSession->mMysteryBox;
}

KinopioHousePresentData* rp::getKinopioHousePresent()
{
    PlaySession* playSession = getPlaySession();
    return playSession->mKinopioHousePresent;
}

bool CounterTimeLimit::isTimeUp()
{
    return al::isNerve((al::LiveActor*)this, &sCounterTimeLimitNrvTimeUp);
}
