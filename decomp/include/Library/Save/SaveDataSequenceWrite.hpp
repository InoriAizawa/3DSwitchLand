#pragma once

#include "Library/Save/SaveDataSequenceBase.hpp"
#include "Types.hpp"

namespace al { class SaveDataHeader; }
namespace al { class SaveDataSequenceWrite; }

// 0xc bytes
class al::SaveDataSequenceWrite : public al::SaveDataSequenceBase
{
public:
    SaveDataSequenceWrite(); // 00103E04
    virtual s32 threadFunc(const char* fileName); // 001E0AE4 v00
    s32 writeFile_(const char* fileName); // 001E0B9C
    void init(al::SaveDataHeader* buffer, u32 size, u32 version); // 001E0B60

    al::SaveDataHeader* mBuffer; // 4
    u32 mSize; // 8
};
