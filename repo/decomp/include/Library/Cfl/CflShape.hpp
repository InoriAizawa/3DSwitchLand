#pragma once

#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CommandList.hpp"
#include "Library/Cfl/Primitive.hpp"
#include "Library/Cfl/VertexAttribute.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002542D0;
struct S_00280790_;
struct S_00281358;
struct S_00281358_;
struct S_002823B0_;
struct S_002823B0__;
struct S_002823B0___;
struct S_00282648;
namespace al { class LiveActor; }
namespace al { class Nerve; }
namespace cfl { class CharModel; }
namespace cfl { class CharModelWork; }
namespace cfl { class Coordinate; }
namespace cfl { class FileAccessor; }
namespace cfl { class Shader; }
namespace cfl { class Shape; }
namespace nngx { class CommandList; }

// A part of a Mii's head: beard, cap, face, forehead, glasses, hair, mask, line of the nose, nose.
// 0x74 bytes, as far as is known
class cfl::Shape
{
public:
    s32 mVertexType; // 0
    s32 mVertexBuffer; // 4
    s32 mVertices; // 8
    s32 mVertexMemoryArea; // C
    s32 mOwnsVertices; // 10
    s32 mVertexStride; // 14
    cfl::VertexAttribute mAttributes[3]; // 18
    s32 mIndexBuffer; // 54
    s32 mIndices; // 58
    s32 mIndexMemoryArea; // 5C
    s32 mOwnsIndices; // 60
    s32 mIndexType; // 64
    s32 mPrimitiveNum; // 68
    cfl::Primitive mPrimitives[1]; // 6C
};

// 0x780 bytes, as far as is known
class cfl::CharModelWork
{
public:
    cfl::Shape mShapes[9]; // 0
    cfl::Texture mFacelineTexture; // 414
    cfl::Texture mCapTexture; // 448
    cfl::Texture mNoselineTexture; // 47C
    cfl::Texture mGlassesTexture; // 4B0
    sead::Vector3f mHairTranslate; // 4E4
    sead::Vector3f mNoseTranslate; // 4F0
    sead::Vector3f mBeardTranslate; // 4FC
    sead::Vector3f mHatTranslate; // 508
    sead::Vector3f mHeadFrontRotate; // 514
    sead::Vector3f mHeadFrontTranslate; // 520
    sead::Vector3f mHeadSideRotate; // 52C
    sead::Vector3f mHeadSideTranslate; // 538
    sead::Vector3f mHeadTopRotate; // 544
    sead::Vector3f mHeadTopTranslate; // 550
    cfl::CharInfo mCharInfo; // 55C
    s32 mMemoryArea; // 67C
    cfl::CharModelWork* unk680; // 680
    s32 mResolution; // 684
    s32 mExpressionFlags; // 688
    s32 mModelFlags; // 68C
    u8 unk690[0x4];
    cfl::CommandList mOpaqueCommands; // 694
    cfl::CommandList mTranslucentCommands; // 6B0
    u8 unk6CC[0x44];
    s32 mMipFilterCommandNum; // 710
    u32* mMipFilterCommands[8]; // 714
    u32* mMaskTextureAddress; // 734
    s32 mTextureEnableCommandNum; // 738
    u32* mTextureEnableCommands[13]; // 73C
    s32 mHairColor; // 770
    u8 unk774[0xc];
};

// 0xc bytes, as far as is known
struct S_00280790_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00281358
{
    S_002542D0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00281358_
{
    s32 unk0; // 0
};

// Where the game's shader for Miis expects its input.
// 0x54 bytes, as far as is known
class cfl::Shader
{
public:
    s32 mProgram; // 0
    s32 mProjectionUniform; // 4
    s32 mPositionUniform; // 8
    s32 mNormalUniform; // C
    s32 mTextureUniform; // 10
    u8 unk14[0x4];
    s32 mPositionAttribute; // 18
    s32 mNormalAttribute; // 1C
    s32 mTexCoordAttribute; // 20
    s32 mTextureUnit; // 24
    s32 mProjectionRegister; // 28
    s32 mPositionRegister; // 2C
    s32 mNormalRegister; // 30
    s32 mTextureRegister; // 34
    s32 mAttributeNum; // 38
    s32 mPositionInput; // 3C
    s32 mNormalInput; // 40
    s32 mTexCoordInput; // 44
    s32 mAttributeMapLow; // 48
    s32 mAttributeMapHigh; // 4C
    s32 mCombinerSource; // 50
};

// 0x4 bytes, as far as is known
struct S_002823B0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002823B0__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002823B0___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00282648
{
    s32 unk0; // 0
};

namespace al { void invalidateClipping(al::LiveActor* actor); } // 00280654
namespace al { bool isNerve(al::LiveActor* actor, al::Nerve* nerve); } // 002806A0
namespace cfl { void readFileAsync(cfl::FileAccessor* file, void* buffer, s32 size, s32 position, s32 callback); } // 002806F0
namespace cfl { void closeFileAsync(cfl::FileAccessor* file, s32 callback); } // 00280760
namespace cfl { void initShape(cfl::CharModelWork* work, CflResourceKind kind, s32 index, sead::Vector3f* offset, f32 scaleX, f32 scaleY, bool isFlip, u8* maskUsage); } // 00280790
namespace nn { namespace fs { s32 createDirectory(const char16* path); } } // 002812E8
void nngxStopCmdlistSave(s32* bufferOffset, s32* bufferSize, s32* requestIndex, s32* requestNum); // 00281358
namespace cfl { void drawShape(cfl::Shape* shape, cfl::Shader* shader); } // 00281404
namespace cfl { s32 bindTexture(cfl::CharModel* model, cfl::Texture* texture, s32 commandAddress); } // 0028186C
void nngxSetCommandGenerationMode(s32 mode); // 00281970
void nngxGetCommandGenerationMode(s32* mode); // 002819A0
void nngxStartCmdlistSave(); // 002819C8
void nngxStopCmdlist(); // 00281A4C
namespace cfl { void suspend(s32 kind); } // 00281C50
namespace cfl { void writeFileAsync(cfl::FileAccessor* file, void* buffer, s32 size, s32 position, bool isFlush, s32 callback); } // 00281C78
namespace nn { namespace math { void MTX34Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b); } } // 00281CF0
void nngxAddVramDmaCommand(void* source, void* destination, s32 size); // 00281DD4
namespace cfl { CflResult recreateDatabase(s32 callback); } // 00281E44
namespace cfl { void drawPrimitive(cfl::Shader* shader, s32 mode, s32 indexNum, u8* indices, f32* positions, f32* normals, f32* texCoords); } // 0028208C
namespace cfl { void setTexture(cfl::Texture* texture, cfl::Shader* shader, s32 filter, s32* addressOffset, s32* filterOffset, s32* enableOffset); } // 002823B0
void glDeleteTextures(s32 num, s32* textures); // 00282648

extern cfl::Coordinate sCflCoordinate;
extern bool sIsCommandListBusy;
extern nngx::CommandList* sBoundCommandList;
