#pragma once

#include "Types.hpp"

namespace nngx { class CommandList; }
namespace nngx { class CommandRequest; }

// A list of requests, with the buffer that the draw commands of its requests lie in.
// 0x3c bytes, as far as is known
class nngx::CommandList
{
public:
    s32 mId; // 0
    u8* mBuffer; // 4
    s32 mBufferSize; // 8
    s32 mUsedBufferSize; // C
    s32 mRunBufferSize; // 10
    s32 mSplitOffset; // 14
    nngx::CommandRequest* mRequests; // 18
    s32 mMaxRequestNum; // 1C
    s32 mRequestNum; // 20
    s32 mStartedRequestNum; // 24
    s32 mRunRequestNum; // 28
    s32 mRunMode; // 2C
    void* mCallback; // 30
    bool mIsCallbackEnabled; // 34
    bool mFlushesOnDraw; // 35
    u8 unk36[0x2];
    nngx::CommandList* mNext; // 38
};
