sead::CalendarTime::CalendarTime(s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second)
    : mDate(year, month, day), mTimeOfDay(hour, minute, second)
{

}
