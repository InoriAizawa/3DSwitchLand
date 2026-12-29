#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001C9F38;
struct S_001CA0D4_0;
struct S_001CA174_0;
namespace al { class FontHolder; }
namespace al { class Resource; }
namespace nw { namespace font { class Font; } }
namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0x4 bytes, as far as is known
struct S_001C9F38
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001CA174_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001CA0D4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The fonts for layouts, by name.
// 0x8 bytes, as far as is known
class al::FontHolder
{
public:
    FontHolder(); // 001BBC0C
    nw::font::Font* findFont(const char* name); // 0024FEA8

    nw::ut::internal::LinkListImpl* mFonts; // 0
    al::Resource* mResource; // 4
};

namespace al { al::FontHolder* getFontHolder(); } // 0024FEB0
