#pragma once

#include "Library/Nn/ShaderAttribute.hpp"
#include "Library/Nn/Texture.hpp"
#include "Library/Nn/TextureNodeType.hpp"
#include "Library/Nn/VertexAttributeArray.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Types.hpp"

struct S_00210610;
struct S_00210848_0;
struct S_00210D60_58;
namespace nngx { class Buffer; }
namespace nngx { class BufferStorage; }
namespace nngx { class ContextState; }
namespace nngx { class ShaderBinary; }
namespace nngx { class ShaderEntry; }
namespace nngx { class Texture2D; }
namespace nngx { class TextureCollection; }
namespace nngx { class TextureCube; }
namespace nngx { class TextureNode; }
namespace nngx { class TextureState; }

// The OpenGL-like state the graphics driver keeps, so that only what has changed is written into the command list.
// 0x758 bytes, as far as is known
class nngx::ContextState
{
public:
    s32 mDirtyFlags; // 0
    s32 mInvalidStateMask; // 4
    s32 mExcludedStateMask; // 8
    bool mIsUpdateForced; // C
    u8 unkD[0x3];
    s32 mDrawMode; // 10
    s32 mLastDrawMode; // 14
    u8 unk18; // 18
    u8 unk19; // 19
    u8 unk1A; // 1A
    bool mHasGeometryShader; // 1B
    s32 mCurrentProgram; // 1C
    s32 mViewportX; // 20
    s32 mViewportY; // 24
    s32 mViewportWidth; // 28
    s32 mViewportHeight; // 2C
    bool mIsViewportSet; // 30
    u8 unk31[0x3];
    s32 mFrontFace; // 34
    s32 mCullFaceMode; // 38
    bool mIsCullFaceEnabled; // 3C
    u8 unk3D[0x3];
    f32 mPolygonOffsetFactor; // 40
    f32 mPolygonOffsetUnits; // 44
    f32 unk48; // 48
    f32 mDepthRangeNear; // 4C
    f32 mDepthRangeFar; // 50
    bool mIsPolygonOffsetFillEnabled; // 54
    u8 unk55[0x3];
    s32 mActiveTexture; // 58
    s32 mTextureBindings2D[3]; // 5C
    s32 mTextureBindingsCube[3]; // 68
    s32 mTextureBindingsLut[32]; // 74
    s32 mTextureCollectionBinding; // F4
    s32 mTextureSamplerTypes[3]; // F8
    bool mIsTexture2DEnabled[3]; // 104
    bool mIsTextureCubeEnabled[3]; // 107
    u8 unk10A[0x2];
    s32 mLoadedLuts[33]; // 10C
    s32 mLutUpdateNums[33]; // 190
    s32 mLutUpdateFirsts[33]; // 214
    f32 mVertexAttributes[48]; // 298
    s32 mVertexAttributeRegisters[36]; // 358
    nngx::VertexAttributeArray mAttributeArrays[12]; // 3E8
    s32 mElementArrayBufferBinding; // 508
    s32 mArrayBufferBinding; // 50C
    s32 mVertexStateCollectionBinding; // 510
    s32 mScissorX; // 514
    s32 mScissorY; // 518
    s32 mScissorWidth; // 51C
    s32 mScissorHeight; // 520
    s32 unk524; // 524
    f32 unk528; // 528
    s32 mStencilFunc; // 52C
    s32 mStencilRef; // 530
    s32 mStencilValueMask; // 534
    s32 mStencilFail; // 538
    s32 mStencilPassDepthFail; // 53C
    s32 mStencilPassDepthPass; // 540
    s32 mDepthFunc; // 544
    s32 mBlendSrcRgb; // 548
    s32 mBlendSrcAlpha; // 54C
    s32 mBlendDstRgb; // 550
    s32 mBlendDstAlpha; // 554
    s32 mBlendEquationRgb; // 558
    s32 mBlendEquationAlpha; // 55C
    f32 mBlendColor[4]; // 560
    s32 mLogicOpMode; // 570
    s32 unk574; // 574
    bool mIsScissorTestEnabled; // 578
    u8 unk579; // 579
    bool mIsStencilTestEnabled; // 57A
    bool mIsDepthTestEnabled; // 57B
    bool mIsBlendEnabled; // 57C
    bool mIsColorLogicOpEnabled; // 57D
    u8 unk57E[0x1];
    bool mIsEarlyDepthTestEnabled; // 57F
    s32 mEarlyDepthFunc; // 580
    bool mColorWriteMask[4]; // 584
    bool mDepthWriteMask; // 588
    u8 unk589[0x3];
    s32 mStencilWriteMask; // 58C
    f32 mClearColor[4]; // 590
    f32 mClearDepth; // 5A0
    s32 mClearEarlyDepth; // 5A4
    s32 mClearStencil; // 5A8
    s32 unk5AC; // 5AC
    s32 unk5B0; // 5B0
    s32 mFrameBufferStatus; // 5B4
    s32 mColorBufferFormat; // 5B8
    s32 mDepthBufferFormat; // 5BC
    bool mHasColorBuffer; // 5C0
    bool mHasDepthBuffer; // 5C1
    bool mHasStencilBuffer; // 5C2
    bool mIsBlock32Mode; // 5C3
    bool mIsDepthStencilCopyEnabled; // 5C4
    u8 unk5C5[0x3];
    s32 mFrameBufferWidth; // 5C8
    s32 mFrameBufferHeight; // 5CC
    u32 mElementArrayAddress; // 5D0
    u32 mVertexAddresses[12]; // 5D4
    s32 mVertexBaseAddress; // 604
    void* mElementArraySource; // 608
    void* mVertexSources[12]; // 60C
    s32 mVertexStrides[12]; // 63C
    bool mIsBufferMissing; // 66C
    u8 unk66D[0x3];
    s32 mTextureUnitRegister; // 670
    s32 mTexture0BorderColor; // 674
    s32 mTexture0Size; // 678
    s32 mTexture0Param; // 67C
    s32 mTexture0Lod; // 680
    s32 mTexture0Addresses[6]; // 684
    s32 mTexture0Shadow; // 69C
    u8 unk6A0[0x8];
    s32 mTexture0Format; // 6A8
    u8 unk6AC[0x8];
    s32 mTexture1BorderColor; // 6B4
    s32 mTexture1Size; // 6B8
    s32 mTexture1Param; // 6BC
    s32 mTexture1Lod; // 6C0
    s32 mTexture1Address; // 6C4
    s32 mTexture1Format; // 6C8
    u8 unk6CC[0x8];
    s32 mTexture2BorderColor; // 6D4
    s32 mTexture2Size; // 6D8
    s32 mTexture2Param; // 6DC
    s32 mTexture2Lod; // 6E0
    s32 mTexture2Address; // 6E4
    s32 mTexture2Format; // 6E8
    u8 unk6EC[0x18];
    s32 mColorBufferPixelSize; // 704
    s32 mDepthBufferFormatRegister; // 708
    u32 mDepthBufferAddress; // 70C
    u32 mColorBufferAddress; // 710
    s32 mDepthBufferSize; // 714
    s32 mColorBufferSize; // 718
    bool mUsesArrayBuffer; // 71C
    u8 unk71D[0x3];
    s32 mUsedArrayNum; // 720
    u32 mUsedAttributeNum; // 724
    s32 mUsedAttributes[12]; // 728
};

// All texture objects, in a hash table by id, and those that are bound now.
// 0x8ac bytes, as far as is known
class nngx::TextureState
{
public:
    nngx::Texture2D* mDefaultTexture2D; // 0
    nngx::TextureCube* mDefaultTextureCube; // 4
    nngx::TextureCollection* mDefaultCollection; // 8
    s32 mDeletedCollection; // C
    nngx::TextureNode* mNodes[512]; // 10
    nngx::TextureNode* mBoundTextures2D[3]; // 810
    nngx::TextureNode* mBoundTexturesCube[3]; // 81C
    nngx::TextureNode* mBoundLuts[32]; // 828
    nngx::TextureNode* mBoundCollection; // 8A8
};

// 0x4 bytes, as far as is known
struct S_00210610
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
class nngx::BufferStorage
{
public:
    u32 mAddress; // 0
    u8* mMainMemoryBuffer; // 4
    void* mSource; // 8
    s32 mSize; // C
    s32 mUsage; // 10
    s32 mArea; // 14
    s32 mMemoryFlags; // 18
};

// 0xc bytes, as far as is known
struct S_00210D60_58
{
    u8 unk0[0xc];
};

// One entry point of a shader binary, with its constants, uniforms and attributes.
// 0xe8 bytes, as far as is known
class nngx::ShaderEntry
{
public:
    bool mIsGeometryShader; // 0
    bool mIsOutputMerged; // 1
    u8 mGeometryShaderMode; // 2
    u8 mFixedPrimitiveRegister; // 3
    u8 mSubdivisionVertexNum; // 4
    u8 mFixedPrimitiveVertexNum; // 5
    u16 mInputRegisterMask; // 6
    u16 mOutputRegisterMask; // 8
    u8 unkA[0x2];
    s32 mInputRegisterNum; // C
    s32 mOutputRegisterNum; // 10
    s32 mMainOffset; // 14
    s32 mMainEndOffset; // 18
    s32 mBoolConstants; // 1C
    s32 mIntConstants[4]; // 20
    void* mConstants; // 30
    s32 mConstantNum; // 34
    s32 mOutputMap[7]; // 38
    s32 mOutputAttributeClock; // 54
    void* mUniforms; // 58
    s32 mUniformNum; // 5C
    nngx::ShaderAttribute mAttributes[16]; // 60
    const char* mSymbolNames; // E0
    s32 mSymbolNameSize; // E4
};

// 0x20 bytes, as far as is known
struct S_00210848_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// A buffer object (mType 0) or a vertex state collection (mType 1).
// 0x10 bytes, as far as is known
class nngx::Buffer
{
public:
    s32 mId; // 0
    s32 mType; // 4
    nngx::BufferStorage* mStorage; // 8
    nngx::Buffer* mNext; // C
};

// A file of vertex and geometry shaders given to glShaderBinary; it goes when the last shader that uses it is deleted.
// 0x24 bytes, as far as is known
class nngx::ShaderBinary
{
public:
    u32* mCode; // 0
    s32 mCodeNum; // 4
    u32* mOperandDescs; // 8
    s32 mOperandDescNum; // C
    nngx::ShaderEntry* mEntries; // 10
    s32 mEntryNum; // 14
    s32 mReferenceNum; // 18
    nngx::ShaderBinary* mPrevious; // 1C
    nngx::ShaderBinary* mNext; // 20
};

// An entry of the hash table that finds a texture object by its id.
// 0x10 bytes, as far as is known
class nngx::TextureNode
{
public:
    void* mObject; // 0
    TextureNodeType mType; // 4
    s32 mId; // 8
    nngx::TextureNode* mNext; // C
};

// 0x78 bytes, as far as is known
class nngx::Texture2D : public nngx::Texture
{
public:
    nngx::TextureImage mImage; // 34
};

namespace nngx { void deleteShaderBinary(nngx::ShaderBinary* binary); } // 0020F688
namespace nngx { void copyTexImage(nngx::Texture* texture, nngx::TextureImage* image, s32 levelNum, s32 format, s32 x, s32 y, s32 width, s32 height, s32 memoryFlags); } // 0020F83C
namespace nngx { void setTexImage(nngx::Texture* texture, nngx::TextureImage* image, s32 levelNum, s32 width, s32 height, s32 format, s32 type, void* data, s32 size, bool isNative, s32 memoryFlags); } // 0020FC2C
namespace nngx { void convertNativeFormat(s32 format, s32* baseFormat, bool* isNative); } // 00210610
namespace nngx { void addDmaRequest(u32 dstAddress, u32 srcAddress, s32 size); } // 002106E8
namespace nngx { void freeBufferStorage(nngx::Buffer* buffer); } // 0021075C
namespace nngx { void addTextureNode(nngx::TextureNode* node, s32 id); } // 00210848
namespace nngx { void copyMemory(void* source, void* destination, s32 size); } // 002108CC
namespace nngx { void updateFrameBuffer(); } // 002108E8
namespace nngx { void updateTextureUnits(s32* dirtyFlags); } // 00210D60
namespace nngx { void updateOtherStates(); } // 00210EC0

extern s32 sBlendFuncRegister;
extern s32 sStencilTestRegister;
extern s32 sStencilOpRegister;
extern s32 sLogicOpRegister;
extern s32 sBlendColorRegister;
extern s32 sEarlyDepthFuncRegister;
extern s32 sEarlyDepthClearRegister;
extern s32 sGasDepthFuncRegister;
