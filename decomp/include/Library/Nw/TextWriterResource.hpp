#pragma once

#include "Library/Nw/TextWriterVertex.hpp"
#include "Types.hpp"

namespace nw { namespace font { class TextWriterResource; } }

// 0xe8 bytes, as far as is known
class nw::font::TextWriterResource
{
public:
    TextWriterResource(); // 002CC050
    void init(void* shader, s32 size); // 002CBA00
    void setPositionZ(f32 z); // 0039086C

    s32 mProgram; // 0
    s32 mTexture; // 4
    nw::font::TextWriterVertex unk8[4]; // 8
    s32 mUniforms[33]; // 58
    void* mLoadedSheet; // DC
    f32 mPositionZ; // E0
    bool mIsInitialized; // E4
    u8 unkE5[0x3];
};
