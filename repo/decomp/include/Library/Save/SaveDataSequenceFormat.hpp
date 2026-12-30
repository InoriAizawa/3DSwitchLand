#pragma once

#include "Library/Save/SaveDataSequenceBase.hpp"
#include "Types.hpp"

namespace al { class SaveDataSequenceFormat; }

// 0xc bytes
class al::SaveDataSequenceFormat : public al::SaveDataSequenceBase
{
public:
    SaveDataSequenceFormat(); // 00103E28
    virtual s32 threadFunc(const char* fileName); // 001E228C v00
    void init(s32 maxFileNum, s32 maxDirectoryNum); // 001E22AC

    s32 mMaxFileNum; // 4
    s32 mMaxDirectoryNum; // 8
};
