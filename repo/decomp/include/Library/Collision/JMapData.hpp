#pragma once

#include "Types.hpp"

// The head of a table. After it one item of 12 bytes for each column: the hash of its name, a mask, the offset in the entry, a shift and a type; then the entries.
// 0x10 bytes, as far as is known
class JMapData
{
public:
    s32 mEntryNum; // 0
    s32 mItemNum; // 4
    s32 mDataOffset; // 8
    s32 mEntrySize; // C
};
