#pragma once

#include "Types.hpp"

namespace al { class CommandListCache; }
namespace al { class CommandListCacheBuffer; }
namespace al { class CommandListCacheWork; }
namespace al { class CommandListSection; }
namespace sead { class Viewport; }

// A command list of its own that is recorded once and then added to the frame's list again and again.
// 0x28 bytes, as far as is known
class al::CommandListCache
{
public:
    CommandListCache(s32 bufferSize, s32 requestNum, bool isCopyCommand, bool isUseBuffer); // 00292BFC
    ~CommandListCache(); // 00250FCC
    void use(); // 0024D124
    void beginRecord(); // 00251128
    void endRecord(); // 00251020

    s32 mCommandList; // 0
    s32 mPrevCommandList; // 4
    s32 mBufferOffset; // 8
    u32 mBufferSize; // C
    s32 mRequestIndex; // 10
    s32 mRequestNum; // 14
    bool mIsCopyCommand; // 18
    bool mIsUseBuffer; // 19
    u8 unk1A[0x2];
    al::CommandListSection* mSection; // 1C
    al::CommandListCacheBuffer* mBuffer; // 20
    al::CommandListCacheWork* mWork; // 24
};

namespace al { void setScissorByViewport(const sead::Viewport& viewport); } // 0024D1D8
