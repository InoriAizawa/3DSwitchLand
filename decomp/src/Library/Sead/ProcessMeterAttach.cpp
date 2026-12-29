#include "Library/Sead/ProcessMeterAttach.hpp"

#include "Library/Sead/ProcessMeter.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ProcessMeter::attachProcessMeterBar(sead::ProcessMeterBarBase* bar)
{
    if (bar->mProcessMeter) return;
    mBars.mStartEnd.insertFront((sead::ListNode*)((u8*)bar + mBarNodeOffset));
    mBars.mCount++;
    bar->setProcessMeter(this);
}
