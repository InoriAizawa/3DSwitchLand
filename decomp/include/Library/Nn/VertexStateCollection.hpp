#pragma once

#include "Library/Nn/VertexAttributeArray.hpp"
#include "Types.hpp"

namespace nngx { class VertexStateCollection; }

// The vertex state that glBindBuffer saves and restores when another collection is bound.
// 0x278 bytes, as far as is known
class nngx::VertexStateCollection
{
public:
    nngx::VertexAttributeArray mAttributeArrays[12]; // 0
    s32 mElementArrayBufferBinding; // 120
    s32 mArrayBufferBinding; // 124
    f32 mVertexAttributes[48]; // 128
    u8 unk1E8[0x90];
};
