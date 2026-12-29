#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class CommandBuffer; } }
namespace nw { namespace gfx { class ResIndexStream; } }

// 0x28 bytes, as far as is known
class nw::gfx::ResIndexStream
{
public:
    s32 mFormat; // 0
    u8 mPrimitiveMode; // 4
    u8 unk5[0x3];
    s32 mStreamSize; // 8
    s32 mStreamOffset; // C
    u8 unk10[0x4];
    s32 mRequestedMemoryArea; // 14
    u32* mCommandCache; // 18
    s32 mCommandCacheSize; // 1C
    s32 mAddress; // 20
    s32 mMemoryArea; // 24
};

// Where commands go instead of the current command list.
// 0x10 bytes, as far as is known
class nw::gfx::CommandBuffer
{
public:
    u32* mBegin; // 0
    u32* mEnd; // 4
    u32* mCurrent; // 8
    s32 mSize; // C
};

namespace nw { namespace gfx { s32 setGeometryShaderCommand(bool isUse); } } // 002B3900
namespace nw { namespace gfx { s32 writeIndexStreamCommands(nw::gfx::CommandBuffer* commandBuffer, nw::gfx::ResIndexStream* stream, bool isGeometryPrimitive); } } // 002B3938
