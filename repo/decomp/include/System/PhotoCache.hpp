#pragma once

#include "Types.hpp"

class DcfNumber;
struct S_0021A994;

// 0x98 bytes, as far as is known
struct S_0021A994
{
    u8 unk0[0x98];
};

s32 wcscmp(const char16* a, const char16* b); // 0021AA94
namespace rp { bool findFreeDcfNumber(DcfNumber* outNumber, s32 archiveType, bool isTwl, DcfNumber* start); } // 0021AAC8
namespace rp { bool findFreeDcfNumberInternal(DcfNumber* outNumber, DcfNumber* start); } // 0021AD54
