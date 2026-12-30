#pragma once

#include "Library/Nn/NngxVertexSource.hpp"
#include "Types.hpp"

class ExceptionGlobals;
struct S_00109C28__0;
struct S_00109CB4_0;
struct S_00109D50_;
struct S_00109D50_18;
struct S_00109F30;
struct S_00109F30__;
struct S_00109F30__14;
namespace al { class ByamlArrayIter; }
namespace al { class ByamlData; }
namespace nn { namespace gr { class RenderState; } }
namespace nn { namespace gr { class ShadowMap; } }
namespace nn { namespace gr { class WBuffer; } }

// Walks through an array of a byaml file.
// 0x4 bytes, as far as is known
class al::ByamlArrayIter
{
public:
    bool getDataByIndex(al::ByamlData* data, s32 index); // 00109CF8

    u32* mData; // 0
};

// 0x1c bytes, as far as is known
class nn::gr::WBuffer
{
public:
    u32* makeCommand(u32* command, bool updatesAccess); // 00109D50

    f32 mWScale; // 0
    bool mIsPolygonOffsetEnabled; // 4
    u8 unk5[0x3];
    f32 mPolygonOffsetUnits; // 8
    f32 mDepthRangeNear; // C
    f32 mDepthRangeFar; // 10
    u8 mDepthBits; // 14
    u8 unk15[0x3];
    nn::gr::RenderState* mRenderState; // 18
};

// 0x18 bytes, as far as is known
struct S_00109D50_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x84 bytes, as far as is known
struct S_00109D50_18
{
    u8 unk0[0x80];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x18 bytes, as far as is known
class nn::gr::ShadowMap
{
public:
    u32* makeCommand(u32* command, bool updatesAccess, bool addsDummy); // 00109F30

    bool mIsEnabled; // 0
    bool mIsPerspective; // 1
    u8 unk2[0x2];
    f32 mDepthBias; // 4
    f32 mDepthScale; // 8
    f32 mPenumbraScale; // C
    f32 mPenumbraBias; // 10
    nn::gr::RenderState* mRenderState; // 14
};

// 0x8 bytes, as far as is known
struct S_00109F30
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x84 bytes, as far as is known
struct S_00109F30__14
{
    u8 unk0[0x80];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x8 bytes, as far as is known
struct S_00109C28__0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00109CB4_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00109F30__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
};

// 0x8 bytes, as far as is known
class al::ByamlData
{
public:
    s32 mValue; // 0
    u8 mType; // 4
    u8 unk5[0x3];
};

ExceptionGlobals** getExceptionGlobalsAddress(); // 0010A0C4
namespace nn { namespace gxlow { void requestDma(u32 destination, u32 source, u32 size, bool isCacheFlushed); } } // 0010A0D0
namespace nn { namespace gxlow { void requestDisplayTransfer(u32 source, s32 sourceWidth, s32 sourceHeight, u32 destination, s32 destinationWidth, s32 destinationHeight, u32 flags); } } // 0010A0EC
namespace nn { namespace gxlow { void requestMemoryFill(u32 start0, u32 end0, u32 value0, u32 control0, u32 start1, u32 end1, u32 value1, u32 control1); } } // 0010A128
namespace nn { namespace gxlow { void requestTextureCopy(u32 source, u32 destination, u32 size, s32 sourceWidth, s32 sourceGap, s32 destinationWidth, s32 destinationGap, u32 flags); } } // 0010A168
s32 _get_lc_ctype(s32 unused, const char* locale); // 0010A1A8
s32 _get_lc_numeric(s32 unused, const char* locale); // 0010A1EC
