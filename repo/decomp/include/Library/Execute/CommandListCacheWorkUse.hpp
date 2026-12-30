#pragma once

#include "Types.hpp"

namespace al { class CommandListCacheWork; }

// 0x18 bytes, as far as is known
class al::CommandListCacheWork
{
public:
    CommandListCacheWork(); // 00103E4C
    void setRange(s32 bufferOffset, s32 bufferSize, s32 requestIndex, s32 requestNum); // 001E4368
    void setCommandList(s32 commandList); // 001E43A0
    bool use(); // 001E42D8

    s32 mCommandList; // 0
    s32 mBufferOffset; // 4
    s32 mBufferSize; // 8
    s32 mRequestIndex; // C
    s32 mRequestNum; // 10
    s32 mBufferTop; // 14
};
