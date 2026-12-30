#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Raw.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamBase.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

void PhotoTime::setNowByDateTime()
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime dateTime;
    nn::fnd::DateTime::getNow(&dateTime);
    nn::fnd::DateTime::getParameters(&dateTimeParameters, &dateTime);
    set(dateTimeParameters.mYear, dateTimeParameters.mMonth, dateTimeParameters.mDay, dateTimeParameters.mHour, dateTimeParameters.mMinute, dateTimeParameters.mSecond);
}

// The time as in Exif data: YYYY:MM:DD hh:mm:ss.
bool PhotoTime::setByString(const char* string)
{
    s32 second[1];
    s32 minute[1];
    s32 hour[1];
    s32 day[1];
    s32 month[1];
    s32 year[1];
    if ((s32)strlen(string) == 0x13 && string[4] == 0x3A && string[7] == 0x3A && string[10] == 32 && string[13] == 0x3A && string[16] == 0x3A && rp::parseDecimal((s32*)year, string, 4) && rp::parseDecimal((s32*)month, &string[5], 2) && rp::parseDecimal((s32*)day, &string[8], 2) && rp::parseDecimal((s32*)hour, &string[11], 2) && rp::parseDecimal((s32*)minute, &string[14], 2) && rp::parseDecimal((s32*)second, &string[17], 2) && set(field<s32>(year, 0x0), field<s32>(month, 0x0), field<s32>(day, 0x0), field<s32>(hour, 0x0), field<s32>(minute, 0x0), field<s32>(second, 0x0))) return true;
    return false;
}

void PhotoWriteParamBase::setUniqueId(u32 uniqueId)
{
    mMakerNote->mUniqueId = uniqueId;
    mIsUniqueIdSet = true;
}
