#include "Library/Sead/CalendarTime.hpp"

#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::CalendarTime::setDate(const nn::fnd::Date& date)
{
    memcpy(this, &date, 0xD);
    mDate.mIsValid = nn::fnd::isValidDate(&mDate.mYear, &mDate.mMonth, &mDate.mDay);
}

sead::CalendarTime::CalendarTime(nn::fnd::DateTimeParameters* parameters)
    : mDate(handedUp((s32)parameters->mYear), handedUp((s32)parameters->mMonth), handedUp((s32)parameters->mDay)),
      mTimeOfDay(handedUp((s32)parameters->mHour), handedUp((s32)parameters->mMinute), handedUp((s32)parameters->mSecond))
{

}
