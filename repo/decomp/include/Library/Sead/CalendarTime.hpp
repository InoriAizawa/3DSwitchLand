#pragma once

#include "Library/Nn/AppletIpc.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class DateTimeParameters; } }
namespace sead { class CalendarTime; }

// 0x1c bytes, as far as is known
class sead::CalendarTime
{
public:
    CalendarTime(nn::fnd::DateTimeParameters* parameters); // 002DA42C
    CalendarTime(s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second); // 002DA4A0
    void setDate(const nn::fnd::Date& date); // 002DA404

    nn::fnd::Date mDate; // 0
    nn::fnd::TimeOfDay mTimeOfDay; // 10
};

// 0xc bytes, as far as is known
class nn::fnd::DateTimeParameters
{
public:
    s32 mYear; // 0
    s8 mMonth; // 4
    s8 mDay; // 5
    s8 mWeekday; // 6
    s8 mHour; // 7
    s8 mMinute; // 8
    s8 mSecond; // 9
    s16 mMillisecond; // A
};
