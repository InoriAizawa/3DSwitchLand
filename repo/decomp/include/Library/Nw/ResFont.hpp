#pragma once

#include "Library/Nw/ResFontBase.hpp"
#include "Types.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x18 bytes
class nw::font::ResFont : public nw::font::ResFontBase
{
public:
    ResFont(); // 002CC350
    ~ResFont(); // 002CC368
    nw::ut::BinaryFileHeader* removeResource(); // 002CB80C
    bool setResource(nw::ut::BinaryFileHeader* data); // 002CC0A0
    void* setDrawBuffer(void* buffer); // 002CC270
    static u32 getDrawBufferSize(nw::ut::BinaryFileHeader* data); // 002CC2B4
    void deleteTextures(); // 002CB7B4
    void initTextures(); // 002CB71C

};
