#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0029A640__0;
namespace nw { namespace gfx { class ResAmbientLight; } }
namespace nw { namespace os { class IAllocator; } }

// 0xc bytes, as far as is known
struct S_0029A640__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xd0 bytes, as far as is known
class nw::gfx::ResAmbientLight : public nw::gfx::ResTransformNode
{
public:
    bool mIsLightEnabled; // B4
    u8 unkB5[0x3];
    f32 mColor[4]; // B8
    u32 unkC8; // C8
    u8 unkCC[0x4];
};

namespace nw { namespace gfx { nw::gfx::ResAmbientLight* createResAmbientLight(nw::os::IAllocator* allocator, const char* name); } } // 0029A734
