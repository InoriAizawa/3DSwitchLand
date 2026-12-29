#pragma once

#include "Types.hpp"

class MiiTexture;
class MiiTextureEntry;
class MiiTextureHolder;
struct S_0024D320_4_0;
struct S_0024D4E8_;
struct S_0024D528_12C;
struct S_0024D528_12C_4;
struct S_0024D528_12C_4_0;
struct S_0024D674__8;
namespace cfl { class StoreData; }
namespace nw { namespace gfx { class ResShader; } }

// 0x4 bytes, as far as is known
struct S_0024D4E8_
{
    nw::gfx::ResShader* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024D674__8
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_0024D320_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0024D528_12C_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// A Mii's picture in one color. The entry is its own list node.
// 0x1c bytes, as far as is known
class MiiTextureEntry
{
public:
    MiiTextureEntry* mPrev; // 0
    MiiTextureEntry* mNext; // 4
    MiiTextureEntry* mEntry; // 8
    MiiTextureHolder* mHolder; // C
    cfl::StoreData* mStoreData; // 10
    s32 mColor; // 14
    MiiTexture* mTexture; // 18
};

// 0x8 bytes, as far as is known
struct S_0024D528_12C
{
    s32* unk0; // 0
    S_0024D528_12C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0024D528_12C_4
{
    S_0024D528_12C_4_0* unk0; // 0
};

namespace nw { namespace gfx { nw::gfx::ResShader* resolveShaderReference(nw::gfx::ResShader** shader); } } // 0024D4E8
