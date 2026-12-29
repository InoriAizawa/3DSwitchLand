#pragma once

#include "Types.hpp"

namespace al { class SaveDataSequenceBase; }

// 0x4 bytes, as far as is known
class al::SaveDataSequenceBase
{
public:
    SaveDataSequenceBase(); // 0028E228
    virtual s32 threadFunc(const char* fileName) = 0; // v00

};
