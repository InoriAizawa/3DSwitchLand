#pragma once

#include "Types.hpp"

struct S_002C9638;
namespace nw { namespace anim { class ResTexturePatternAnimMember; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002C9638
{
    nw::anim::ResTexturePatternAnimMember* unk0; // 0
};

// 0x18 bytes, as far as is known
class nw::anim::ResTexturePatternAnimMember
{
public:
    u8 unk0[0x10];
    s32 mTextureNum; // 10
    s32 mTexturesOffset; // 14
};

namespace nw { namespace gfx { s32 setupTexturePatternAnimMember(nw::anim::ResTexturePatternAnimMember** member, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002C9638
