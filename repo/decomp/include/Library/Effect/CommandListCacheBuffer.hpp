#pragma once

#include "Types.hpp"

namespace al { class CommandListCacheBuffer; }
namespace al { class CommandListSection; }

// 0xc bytes, as far as is known
class al::CommandListCacheBuffer
{
public:
    CommandListCacheBuffer(); // 0028EC90
    void store(al::CommandListSection* section, bool isUseSectionMemory); // 001D46FC
    void copyToVideoMemory(); // 001D4774
    bool use(); // 001E1698
    void allocate(u32 size); // 00103B48
    void setCommands(void* commands, s32 size, bool isNoCopy); // 00248D7C

    void* mMemory; // 0
    u32 mSize; // 4
    void* mVideoMemory; // 8
};
