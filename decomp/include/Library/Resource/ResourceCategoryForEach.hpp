#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00399500_;
struct S_00399500_0;
namespace al { class Resource; }
namespace al { class ResourceShaderSetter; }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace sead { class StrTreeMapNode; }

// Gives the model file of each resource of a category the shaders of "ObjectData/Shader".
// 0x4 bytes, as far as is known
class al::ResourceShaderSetter
{
public:
    void setup(sead::StrTreeMapNode* node); // 00399500

    nw::gfx::ResGraphicsFile** mShaderFile; // 0
};

// 0x1c bytes, as far as is known
struct S_00399500_
{
    u8 unk0[0x10];
    sead::SafeString unk10; // 10
    al::Resource* unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_00399500_0
{
    s32 unk0; // 0
};
