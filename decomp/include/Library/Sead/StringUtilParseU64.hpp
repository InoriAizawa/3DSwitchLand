#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0039A58C;
namespace sead { class SafeStringIterator; }

// 0x8 bytes, as far as is known
struct S_0039A58C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace sead { namespace StringUtil { bool tryParseU64(u64* value, const sead::SafeString& string, s32 base); } } // 0039A35C
namespace sead { namespace StringUtil { bool tryParseDigits(u64* value, sead::SafeStringIterator* iterator, s32 base); } } // 0039A58C
