#pragma once

#include "Types.hpp"

class DcfNumber;

// An entry of the sorted list of photos: the day it was taken (bits 0 to 17), its index in the archive's table (18 to 31), then the archive (bits 0 and 1: 0 the console's own memory, 1 the SD card), the type (2 to 4) and the DCF number.
// 0x8 bytes, as far as is known
class PhotoKey
{
public:
    PhotoKey(); // 002FF6B0
    void clear(); // 0021D748
    s32 getType(); // 002121B0
    s32 getDay(); // 002121C0
    s32 getArchiveType(); // 0021D978
    s32 getIndex(); // 0021D324
    void setType(s32 type); // 0021D654
    void setDay(s32 day); // 0021D568
    void setIndex(s32 index); // 0021D718
    void setArchiveType(s32 archiveType); // 0021D730
    void setDcfNumber(const DcfNumber& number); // 0021D5DC

    u32 mDayAndIndex; // 0
    u32 mFlags; // 4
};
