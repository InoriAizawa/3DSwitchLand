#pragma once

#include "Types.hpp"

class PhotoTime;
struct S_0021B97C;
namespace nn { namespace fnd { class DateTime; } }

// 0x4 bytes, as far as is known
struct S_0021B97C
{
    s32 unk0; // 0
};

// Seconds, without a time zone; only the years 1900 to 2150 are valid.
// 0x8 bytes, as far as is known
class PhotoTime
{
public:
    void clear(); // 0021A5D8
    void setNow(); // 0021BD38
    bool set(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second); // 0021B9E8
    bool isOutOfRange(); // 002194A0
    static void getMax(PhotoTime* outTime); // 0021BB54
    static void getMin(PhotoTime* outTime); // 0021BBFC
    static void toDateTime(nn::fnd::DateTime* outDateTime, PhotoTime* time); // 00219440
    void setSeconds(s32 unused, s64 seconds); // 002FE2AC
    void setByDateTime(nn::fnd::DateTime* dateTime); // 0021DE78
    void setNowByDateTime(); // 002FE324
    bool setByString(const char* string); // 002FE370
    void format(const char* outString); // 0037440C
    void get(s32* outYear, s32* outMonth, s32* outDay, s32* outHour, s32* outMinute, s32* outSecond); // 0037429C

    u32 mSecondsLow; // 0
    s32 mSecondsHigh; // 4
};

namespace rp { bool parseDecimal(s32* outValue, const char* text, s32 maxLength); } // 0021B97C
namespace nn { namespace fnd { bool isValidDateTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond); } } // 0021BAE4
