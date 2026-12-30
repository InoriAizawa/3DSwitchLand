#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Types.hpp"

namespace sead { class GameFrameworkCtrCreateArg; }
namespace sead { class GfxMemoryMgrCtr; }

// 0x50 bytes, as far as is known
class sead::GameFrameworkCtrCreateArg
{
public:
    s32 mUpperWidth; // 0
    s32 mUpperHeight; // 4
    s32 mLowerWidth; // 8
    s32 mLowerHeight; // C
    s32 mUpperX; // 10
    s32 mUpperY; // 14
    s32 mLowerX; // 18
    s32 mLowerY; // 1C
    s32 mVSyncInterval; // 20
    sead::Color4f mClearColor; // 24
    s32 mCommandBufferSize; // 34
    s32 mCommandRequestNum; // 38
    sead::GfxMemoryMgrCtr* mGfxMemoryMgr; // 3C
    u32 mGfxHeapSize; // 40
    s32 mDisplayBufferFormat; // 44
    u8 unk48[0x8];
};
