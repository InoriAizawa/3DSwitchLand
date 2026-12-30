sead::CalendarTime::CalendarTime(nn::fnd::DateTimeParameters* parameters)
    : mDate(handedUp((s32)parameters->mYear), handedUp((s32)parameters->mMonth), handedUp((s32)parameters->mDay)),
      mTimeOfDay(handedUp((s32)parameters->mHour), handedUp((s32)parameters->mMinute), handedUp((s32)parameters->mSecond))
{

}
