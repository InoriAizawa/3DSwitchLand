#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class NoteObjMelody
{
public:
    const char* mBgmName; // 0
    s32 mNoteNum; // 4
};
