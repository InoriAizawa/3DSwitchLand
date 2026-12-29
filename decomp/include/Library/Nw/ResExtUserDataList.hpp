#pragma once

#include "Library/Nw/Color8.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0010C51C;
struct S_0010C51C_;
struct S_002B6D8C;
struct S_002B6D8C_0;
struct S_0033CBFC_0;
struct S_0033CBFC_14;
namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResExtUserDataList; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0xc bytes, as far as is known
struct S_0010C51C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0010C51C
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002B6D8C
{
    S_002B6D8C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_002B6D8C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
class nw::lyt::ResExtUserDataList
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    u16 mNum; // 8
    u8 unkA[0x2];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    u16 unk18; // 18
    u8 unk1A[0x2];
};

// 0x74 bytes, as far as is known
class nw::lyt::ResPane
{
public:
    u8 unk0[0x8];
    u8 mFlags; // 8
    u8 mBasePosition; // 9
    u8 mAlpha; // A
    u8 unkB[0x1];
    char mName[16]; // C
    char mUserData[8]; // 1C
    sead::Vector3f mTranslate; // 24
    sead::Vector3f mRotate; // 30
    sead::Vector2f mScale; // 3C
    sead::Vector2f mSize; // 44
    u16 mTextBufferSize; // 4C
    u16 mTextSize; // 4E
    u16 mMaterialIndex; // 50
    u16 mFontIndex; // 52
    u8 mTextPosition; // 54
    u8 mTextAlignment; // 55
    u8 unk56[0x2];
    s32 mTextOffset; // 58
    nw::ut::Color8 mTextColors[2]; // 5C
    sead::Vector2f mFontSize; // 64
    f32 mCharSpace; // 6C
    f32 mLineSpace; // 70
};

// 0x6c bytes, as far as is known
struct S_0033CBFC_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
};

// 0xb4 bytes, as far as is known
struct S_0033CBFC_14
{
    S_0033CBFC_14* unk0; // 0
    u8 unk4[0xaf];
    u8 unkB3; // B3
};

namespace nw { namespace math { void multTranslateScale(sead::Matrix34f* out, sead::Matrix34f* matrix, sead::Vector2f* scale, sead::Vector3f* translate); } } // 0010C51C
namespace nw { namespace lyt { bool equalsPaneName(const char* a, const char* b); } } // 002B9988
namespace nw { namespace lyt { void unbindAnimationLinks(nw::ut::internal::LinkListImpl* links, nw::lyt::AnimTransform* animation); } } // 002B9A10
namespace nw { namespace lyt { void drawPaneTree(nw::lyt::Pane* pane, nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer); } } // 0033CBFC
