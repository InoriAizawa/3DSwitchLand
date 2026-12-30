#pragma once

#include "Types.hpp"

namespace al { class MessageTagProcessorBase; }
namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace ut { class Rect; } }

// Skips the tags of a message and handles tabs and line ends.
// 0x4 bytes, as far as is known
class al::MessageTagProcessorBase
{
public:
    MessageTagProcessorBase(); // 001E55D8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 process(s32 code, nw::font::PrintContext* context); // 001E5474 v08
    virtual s32 calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context); // 001E558C v0C

};
