#pragma once

#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/TextWriterResource.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0022824C_10;
struct S_0022824C_14;
struct S_0022824C_1C;
struct S_002284D8;
struct S_002B917C_4;
struct S_002B917C_8;
struct S_002B917C_C;
struct S_002B917C_C_0;
struct S_002C9E60_14;
namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace lyt { class GraphicsResource; } }
namespace nw { namespace ut { class Color8; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x28 bytes, as far as is known
struct S_0022824C_1C
{
    u8 unk0[0x28];
};

// 0x40 bytes, as far as is known
struct S_002284D8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0xc bytes, as far as is known
struct S_002B917C_4
{
    u8 unk0[0xc];
};

// 0x10 bytes, as far as is known
struct S_002B917C_C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002C9E60_14
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0022824C_10
{
    nw::lyt::ResourceAccessor unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x2dc bytes, as far as is known
class nw::lyt::GraphicsResource
{
public:
    GraphicsResource(); // 002B5AB0
    void finishSetup(); // 002B5600
    void setResource(s32 index, void* data, s32 size, bool isDelete); // 002B5710
    const char16* getResourcePath(s32 index); // 002B5940
    void createVertexBuffers(); // 002B5A28

    void* mFontShader; // 0
    s32 mFontShaderSize; // 4
    nw::font::TextWriterResource mTextWriterResource; // 8
    nw::font::WideTextWriter mTextWriter; // F0
    s32 mProgram; // 154
    s32 mSimpleProgram; // 158
    sead::Matrix34f mMatrix; // 15C
    u8 unk18C[0x10];
    s32 mUniforms[79]; // 19C
    u8 unk2D8[0x3];
    bool mIsInitialized; // 2DB
};

// 0x4 bytes, as far as is known
struct S_002B917C_C
{
    S_002B917C_C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002B917C_8
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// The letters of a string and the GPU commands made of them, so that a text that stays the same isn't worked out again.
// 0x4c bytes, as far as is known
class nw::font::DispStringBuffer
{
public:
    DispStringBuffer(s32 charNum); // 002CB998
    static s32 getCommandNum(s32 charNum); // 002CB988

    u32 mMaxCharNum; // 0
    u16 mCharNum; // 4
    u16 mVisibleCharNum; // 6
    bool mIsCommandBuilt; // 8
    u8 unk9[0x3];
    u8* mDrawnFlags; // C
    u32* mCommands; // 10
    s32 mCommandNum; // 14
    s32 mMaxCommandNum; // 18
    s32 mColorCommandIndex; // 1C
    u8 mCharData[44]; // 20
};

// 0x18 bytes, as far as is known
struct S_0022824C_14
{
    u8 unk0[0x18];
};

namespace nw { namespace font { void calcVertexColors(f32* out, nw::ut::Color8* textColors, s32 gradationMode); } } // 002284D8
namespace nw { namespace lyt { void freeMemory(void* memory); } } // 0022D7F8
void glDeleteShader(s32 shader); // 0022D814
namespace nw { namespace lyt { void* allocMemory(u32 size, u32 alignment); } } // 0022D900

extern nw::ut::internal::RuntimeTypeInfo sTextBoxTypeInfo;
extern s32 data_003F03E4;
