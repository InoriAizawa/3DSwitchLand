#pragma once

#include "Library/Message/MessageTagProcessorBase.hpp"
#include "Types.hpp"

class LmsBinary;
struct S_001BF678;
struct S_001BF678_0;
struct S_001D8748_0;
struct S_001D8CAC_0;
struct S_001D8CAC_14;
struct S_001D8CAC_F4;
struct S_001DAD38_0;
struct S_00244B08_;
struct S_00244B2C_0;
namespace al { class MessageProject; }
namespace al { class MessageTag; }
namespace al { class MessageTagData; }
namespace al { class MessageTagProcessor; }
namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace ut { class Color8; } }
namespace nw { namespace ut { class Rect; } }

// 0x10 bytes, as far as is known
struct S_001D8CAC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001DAD38_0
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_00244B08_
{
    u8 unk0[0x4];
};

// 0x19 bytes, as far as is known
struct S_001D8CAC_F4
{
    u8 unk0[0x18];
    u8 unk18; // 18
};

// A tag inside a message's text, after its mark: which one it is and how many bytes of parameters follow.
// 0x6 bytes, as far as is known
class al::MessageTagData
{
public:
    u16 mGroup; // 0
    u16 mTag; // 2
    u16 mParamSize; // 4
};

// 0x8 bytes, as far as is known
struct S_00244B2C_0
{
    u8 unk0[0x6];
    u16 unk6; // 6
};

// 0x28 bytes, as far as is known
struct S_001BF678_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_001D8748_0
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_001D8CAC_14
{
    S_001D8CAC_14* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BF678
{
    S_001BF678_0* unk0; // 0
};

// Carries out the tags of a message: colors, ruby, page breaks, pictures and numbers.
// 0x1c bytes
class al::MessageTagProcessor : public al::MessageTagProcessorBase
{
public:
    MessageTagProcessor(al::MessageProject* project, nw::lyt::TextBox* textBox); // 001D8CAC
    virtual s32 process(s32 code, nw::font::PrintContext* context); // 001D8A4C v08
    virtual s32 calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context); // 001D8B94 v0C
    s32 processSystemTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context); // 001D8748
    s32 skipTag(nw::ut::Rect* rect, nw::font::PrintContext* context); // 001E555C

    al::MessageProject* mProject; // 4
    f32 unk8; // 8
    f32 unkC; // C
    u32 mBaseColor; // 10
    nw::lyt::TextBox* mTextBox; // 14
    bool mIsShadow; // 18
    u8 unk19[0x3];
};

const char* LMS_GetTagGroupName(LmsBinary* project, s32 group); // 0011091C
const char* LMS_GetTagName(LmsBinary* project, s32 group, s32 tag); // 0011093C
namespace al { nw::font::Font* getRubyFont(); } // 001BF678
namespace al { nw::font::Font* getPictureFont(); } // 001CBE48
namespace al { void getMessageColor(nw::ut::Color8* color, s32 index); } // 001CD60C
namespace al { void printString(nw::ut::Rect* rect, u16* string, nw::font::PrintContext* context); } // 001DAAFC
namespace al { s32 processNumberTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context); } // 001DAD38
namespace al { s32 processPictureFontTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context, bool isShadow); } // 001DAE18
namespace al { s32 processColorTag(nw::ut::Rect* rect, al::MessageTag* tag, nw::font::PrintContext* context, nw::ut::Color8* baseColor, bool isShadow); } // 001DAFA0
namespace al { s32 processPageBreakTag(); } // 001DB084
namespace al { const char* getMessageTagName(s32 group, s32 tag); } // 00244B44
