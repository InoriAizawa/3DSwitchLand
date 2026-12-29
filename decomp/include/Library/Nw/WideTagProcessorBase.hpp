#pragma once

#include "Types.hpp"

namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace font { class WideTagProcessorBase; } }
namespace nw { namespace font { class WideTextWriter; } }
namespace nw { namespace ut { class Rect; } }

// 0x14 bytes, as far as is known
class nw::font::PrintContext
{
public:
    nw::font::WideTextWriter* mWriter; // 0
    u16* mString; // 4
    f32 mOriginX; // 8
    f32 mOriginY; // C
    s32 mIsFirstLetter; // 10
};

// 0x4 bytes, as far as is known
class nw::font::WideTagProcessorBase
{
public:
    virtual ~WideTagProcessorBase(); // 00395108 v00
    virtual s32 process(s32 code, nw::font::PrintContext* context); // 00394E48 v08
    virtual s32 calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context); // 00394F28 v0C

};
