#pragma once

#include "Library/Cfl/CflCombiner.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflTextureFormat.hpp"
#include "Types.hpp"

struct S_00283A3C;
struct S_00283D70_54;
namespace cfl { class MaskPart; }
namespace cfl { class Shader; }
namespace cfl { class Texture; }
namespace cfl { class TextureHead; }
namespace nngx { class TextureState; }

// 0x34 bytes, as far as is known
class cfl::Texture
{
public:
    s32 mId; // 0
    s32 mWidth; // 4
    s32 mHeight; // 8
    s32 mTextureWidth; // C
    s32 mTextureHeight; // 10
    s32 mMipNum; // 14
    s32 mWrapS; // 18
    s32 mWrapT; // 1C
    void* mImage; // 20
    CflTextureFormat mFormat; // 24
    s32 mData; // 28
    s32 mMemoryArea; // 2C
    s32 mOwnsMemory; // 30
};

// An eye, eyebrow, mouth, half of the mustache or mole on the texture that lies over the face.
// 0x4c bytes, as far as is known
class cfl::MaskPart
{
public:
    f32 mX; // 0
    f32 mY; // 4
    f32 mWidth; // 8
    f32 mHeight; // C
    f32 mRotation; // 10
    s32 mOrigin; // 14
    cfl::Texture mTexture; // 18
};

// 0x4 bytes, as far as is known
struct S_00283A3C
{
    cfl::Texture* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00283D70_54
{
    u8 unk0[0x4];
};

// What a texture of the resource file starts with; its image follows.
// 0x8 bytes, as far as is known
class cfl::TextureHead
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
    u8 mMipNum; // 4
    u8 mFormat; // 5
    u8 mWrapS; // 6
    u8 mWrapT; // 7
};

void glCopyTexImage2D(s32 target, s32 level, s32 internalFormat, s32 x, s32 y, s32 width, s32 height); // 00282B7C
void glBindTexture(s32 target, s32 texture); // 00282D18
void glGenTextures(s32 num, s32* textures); // 0028358C
namespace cfl { void drawMaskPart(cfl::MaskPart* part); } // 002836F8
namespace cfl { void setCombiner(cfl::Shader* shader, CflCombiner combiner, bool isResetOthers); } // 00283958
namespace cfl { void setRenderTarget(cfl::Texture** target, s32 width, s32 height, bool isClear, u32 clearColor, bool isClearBehind); } // 00283A3C
namespace cfl { void initTextureFromData(cfl::Texture* texture, cfl::TextureHead* data, s32 memoryArea); } // 00283CBC
namespace cfl { s32 readResource(void* buffer, CflResourceKind kind, s32 index); } // 00283D14
namespace cfl { void calcDatabaseCrc(); } // 00283D90
void glUniform4fv(s32 location, s32 count, f32* values); // 00283E18

extern s32 cCflBitsPerPixel[8];
extern nngx::TextureState* sTextureState;
