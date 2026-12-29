#pragma once

#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00223B8C_;
struct S_00223B8C_14;
struct S_00223C9C;
struct S_00223C9C__4;
struct S_002D9D90;
struct S_002DA158;
struct S_003378C4;
struct S_003378C4__4;
struct S_00337940;
struct S_00337940__4;
struct S_00337998;
namespace nn { namespace gr { class RenderBuffer; } }
namespace nn { namespace gr { class Scissor; } }
namespace nn { namespace gr { class Viewport; } }
namespace sead { class Color4f; }
namespace sead { class GraphicsCtr; }

// 0x84 bytes, as far as is known
struct S_00223B8C_14
{
    u8 unk0[0x80];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x84 bytes, as far as is known
struct S_00223C9C__4
{
    u8 unk0[0x50];
    u8 unk50; // 50
    u8 unk51[0x2f];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x10 bytes, as far as is known
struct S_002DA158
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x84 bytes, as far as is known
struct S_003378C4__4
{
    u8 unk0[0x80];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x84 bytes, as far as is known
struct S_00337940__4
{
    u8 unk0[0x80];
    nn::gr::FrameBufferAccess unk80; // 80
};

// 0x1c bytes, as far as is known
class nn::gr::Scissor
{
public:
    u32* makeCommand(u32* command); // 00337998

    bool mIsEnabled; // 0
    u8 unk1[0x3];
    s32 mX; // 4
    s32 mY; // 8
    s32 mWidth; // C
    s32 mHeight; // 10
    s32 mScreenWidth; // 14
    s32 mScreenHeight; // 18
};

// 0x10 bytes, as far as is known
class nn::gr::Viewport
{
public:
    u32* makeCommand(u32* command); // 003380AC

    s32 mX; // 0
    s32 mY; // 4
    s32 mWidth; // 8
    s32 mHeight; // C
};

// 0x10 bytes, as far as is known
struct S_00337998
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x28 bytes, as far as is known
struct S_002D9D90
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
};

// 0xc0 bytes, as far as is known
struct S_00223C9C
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002204F4_ unk8; // 8
};

// 0xc0 bytes, as far as is known
struct S_003378C4
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002204F4_ unk8; // 8
};

// 0xc0 bytes, as far as is known
struct S_00337940
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002204F4_ unk8; // 8
};

// 0xc8 bytes, as far as is known
struct S_00223B8C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    S_002204F4_ unk10; // 10
};

// Sets the render states of the 3DS's graphics chip by writing commands into the bound command list; only one thread at a time.
// 0x100 bytes
class sead::GraphicsCtr : public sead::IDisposer
{
public:
    GraphicsCtr(); // 0010482C
    ~GraphicsCtr(); // 002F28B4
    virtual void initializeImpl_(); // 002D9D00 v08
    virtual void clearImpl_(u32 flags, const sead::Color4f& color, s32 stencil, f32 depth); // 002DA1E8 v0C
    virtual void setViewportImpl_(f32 x, f32 y, f32 width, f32 height); // 002D9D90 v10
    virtual void setScissorImpl_(f32 x, f32 y, f32 width, f32 height); // 002D9D04 v14
    virtual void setDepthTestEnableImpl_(bool isEnabled); // 002DA028 v18
    virtual void setDepthWriteEnableImpl_(bool isEnabled); // 002DA0C0 v1C
    virtual void setDepthFuncImpl_(s32 func); // 002D9DE0 v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void setCullingModeImpl_(s32 mode); // 002D9ED0 v28
    virtual void setBlendEnableImpl_(bool isEnabled); // 002D9E30 v2C
    virtual void setBlendFactorImpl_(s32 srcRgb, s32 dstRgb, s32 srcAlpha, s32 dstAlpha); // 002D9E74 v30
    virtual void setBlendEquationImpl_(s32 rgb, s32 alpha); // 002D9F40 v34
    virtual void setBlendConstantColorImpl_(const sead::Color4f& color); // 002DA158 v38
    virtual void lockImpl_(); // 002D9F3C v3C
    virtual void unlockImpl_(); // 002D9FE0 v40
    virtual void waitForVBlankImpl_(); // 002D9E24 v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual void setAlphaTestEnableImpl_(bool isEnabled); // 002D9FE4 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void setStencilTestEnableImpl_(bool isEnabled); // 002DA104 v54
    virtual void setStencilTestFuncImpl_(s32 func, s32 ref, s32 mask); // 002DA06C v58
    virtual void setStencilTestOpImpl_(s32 fail, s32 depthFail, s32 depthPass); // 002D9F8C v5C
    sead::GraphicsCtr* constructBase_(); // 00105E8C
    void lockDrawContext(); // 0028EECC
    void unlockDrawContext(); // 0028ECA4
    void initialize(); // 00104E80

    s32 mOwnerThread; // 10
    s32 mLockCount; // 14
    sead::CriticalSection mCriticalSection; // 18
    u8 unk34[0x1c];
    nn::gr::RenderState mRenderState; // 50
    nn::gr::Viewport mViewport; // D4
    nn::gr::Scissor mScissor; // E4
};

void nngxWaitVSync(s32 display); // 00223C1C
void nngxAddMemoryFillCommand(u32 startAddress0, s32 size0, u32 data0, s32 width0, u32 startAddress1, s32 size1, u32 data1, s32 width1); // 00390ED8
namespace nn { namespace gr { u32* makeOutputStateResetCommand(u32* command, bool flushesFrameBuffer); } } // 001EE9A8

extern s32 sUpperVBlankCount;
extern s32 sLowerVBlankCount;
extern nn::gr::RenderBuffer sBoundRenderBuffer;
extern u8 data_0041E238[];
