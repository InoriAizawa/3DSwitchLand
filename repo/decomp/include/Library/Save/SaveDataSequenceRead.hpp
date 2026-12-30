#pragma once

#include "Library/Save/SaveDataSequenceBase.hpp"
#include "Types.hpp"

namespace al { class SaveDataHeader; }
namespace al { class SaveDataSequenceRead; }

// 0x14 bytes
class al::SaveDataSequenceRead : public al::SaveDataSequenceBase
{
public:
    SaveDataSequenceRead(); // 00103DD8
    virtual s32 threadFunc(const char* fileName); // 001DDD30 v00
    s32 readFile_(const char* fileName, u32* readSize); // 001DDDF0
    void init(al::SaveDataHeader* buffer, u32 size, u32 version); // 001DDFB0

    al::SaveDataHeader* mBuffer; // 4
    u32 mSize; // 8
    u32 mVersion; // C
    bool mIsBroken; // 10
    u8 unk11[0x3];
};
