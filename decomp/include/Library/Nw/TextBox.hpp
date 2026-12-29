#pragma once

#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Pane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class WideTagProcessorBase; } }
namespace nw { namespace font { class WideTextWriter; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class ResBlockSet; } }
namespace nw { namespace lyt { class ResPane; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x108 bytes, as far as is known
class nw::lyt::TextBox : public nw::lyt::Pane
{
public:
    TextBox(nw::lyt::ResPane* resTextBox, const nw::lyt::ResBlockSet& blockSet); // 002B917C
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033DEE8 v08
    virtual void getVtxColor(nw::lyt::Pane* pane, s32 index); // 0033DD44 v0C
    virtual void setVtxColorElement(s32 index, u8 value); // 002B8FE0 v20
    virtual u8 getMaterialNum(); // 0033DE20 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 0033DD34 v28
    virtual void drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer); // 0033DEF4 v68
    virtual u16 getStringBufferLength() { return 0; } // never called: not in the game, v6C
    virtual void allocStringBuffer(u16 maxLength); // 0022D728 v70
    virtual void freeStringBuffer(); // 002B8F0C v74
    virtual u16 setString(const char16* string, u16 start) { return 0; } // never called: not in the game, v78
    virtual s32 setString(const char16* string, u16 start, u16 length); // 002B90F0 v7C
    void setupTextWriter(nw::font::WideTextWriter* writer); // 002B8D58
    void updateDisplayString(nw::lyt::Drawer* drawer); // 002B8F4C
    void init(u16 maxLength); // 002B8FF8
    F2 calcTextOffset(const sead::Vector2f& size, bool isRounded); // 0033DD70
    void calcTextMtx(sead::Matrix34f* out); // 0033DE30

    const char16* mTextBuffer; // D4
    nw::ut::Color8 mTextColors[2]; // D8
    nw::font::Font* mFont; // E0
    sead::Vector2f mFontSize; // E4
    f32 mLineSpace; // EC
    f32 mCharSpace; // F0
    nw::font::WideTagProcessorBase* mTagProcessor; // F4
    u16 mTextBufferSize; // F8
    u16 mTextLength; // FA
    u8 mTextPosition; // FC
    u8 mBits; // FD
    u8 unkFE[0x2];
    nw::lyt::Material* mMaterial; // 100
    nw::font::DispStringBuffer* mDisplayStringBuffer; // 104
};
