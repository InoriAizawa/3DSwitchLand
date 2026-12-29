#pragma once

#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TexCoordAry.hpp"
#include "Library/Nw/WindowInflation.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_00215394;
struct S_002B89EC_8;
struct S_0033CCEC_14;
struct S_0033CCEC_14_34;
struct S_0033CCEC_1C;
struct S_0033CCEC_1C_34;
struct S_0033CCEC_4;
struct S_0033CCEC_4_34;
struct S_0033CCEC_C;
struct S_0033CCEC_C_34;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResWindow; } }
namespace nw { namespace lyt { class TexCoordQuad; } }
namespace nw { namespace lyt { class TexSize; } }
namespace nw { namespace lyt { class Window; } }
namespace nw { namespace lyt { class WindowFrame; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4 bytes, as far as is known
class nw::lyt::TexSize
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
};

// 0x8 bytes, as far as is known
class nw::lyt::WindowFrame
{
public:
    u8 mTextureFlip; // 0
    u8 unk1[0x3];
    nw::lyt::Material* mMaterial; // 4
};

// 0xc bytes, as far as is known
struct S_002B89EC_8
{
    u8 unk0[0xc];
};

// 0xa bytes, as far as is known
struct S_0033CCEC_C_34
{
    u8 unk0[0x8];
    u16 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0033CCEC_1C_34
{
    u8 unk0[0xa];
    u16 unkA; // A
};

// 0xa bytes, as far as is known
struct S_0033CCEC_14_34
{
    u8 unk0[0x8];
    u16 unk8; // 8
};

// 0x38 bytes, as far as is known
struct S_0033CCEC_4
{
    u8 unk0[0x30];
    s32 unk30; // 30
    S_0033CCEC_4_34* unk34; // 34
};

// 0xc bytes, as far as is known
struct S_0033CCEC_4_34
{
    u8 unk0[0x8];
    u16 unk8; // 8
    u16 unkA; // A
};

// 0x38 bytes, as far as is known
struct S_0033CCEC_C
{
    u8 unk0[0x30];
    s32 unk30; // 30
    S_0033CCEC_C_34* unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_0033CCEC_1C
{
    u8 unk0[0x30];
    s32 unk30; // 30
    S_0033CCEC_1C_34* unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_0033CCEC_14
{
    u8 unk0[0x30];
    s32 unk30; // 30
    S_0033CCEC_14_34* unk34; // 34
};

// 0x20 bytes, as far as is known
class nw::lyt::TexCoordQuad
{
public:
    sead::Vector2f mLeftTop; // 0
    sead::Vector2f mRightTop; // 8
    sead::Vector2f mLeftBottom; // 10
    sead::Vector2f mRightBottom; // 18
};

// 0x68 bytes, as far as is known
struct S_00215394
{
    u8 unk0[0x60];
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x16c bytes, as far as is known
class nw::lyt::Window : public nw::lyt::Pane
{
public:
    Window(nw::lyt::ResWindow* resWindow, nw::lyt::ResBlockSet* blockSet); // 002B89EC
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CE60 v08
    virtual void setVtxColorElement(s32 index, u8 value); // 002B89D4 v20
    virtual u8 getMaterialNum(); // 0033CE50 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 0033CCAC v28
    virtual nw::lyt::Material* findMaterialByName(const char* name, bool isRecursive); // 002B88E0 v30
    virtual void drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer); // 0033CE6C v68
    F4 getFrameSize(s32 frameNum, nw::lyt::WindowFrame* frames); // 0033CCEC

    s32 mTexCoordNum; // D4
    f32 mTexCoords[24]; // D8
    nw::lyt::WindowInflation mContentInflation; // 138
    nw::ut::Color8 mVtxColors[4]; // 148
    nw::lyt::TexCoordAry mTexCoordAry; // 158
    nw::lyt::WindowFrame* mFrames; // 160
    u8 mFrameNum; // 164
    u8 unk165[0x3];
    nw::lyt::Material* mMaterial; // 168
};

namespace nw { namespace lyt { void calcLeftBottomTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip); } } // 00214AD0
namespace nw { namespace lyt { void calcRightBottomTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip); } } // 00214C10
namespace nw { namespace lyt { void calcRightTopTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip); } } // 00214D50
namespace nw { namespace lyt { void calcLeftTopTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip); } } // 00214E90
