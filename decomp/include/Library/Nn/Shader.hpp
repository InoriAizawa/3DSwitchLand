#pragma once

#include "Types.hpp"

namespace nngx { class Shader; }
namespace nngx { class ShaderBinary; }

// An OpenGL shader object: one executable of a shader binary.
// 0x1c bytes, as far as is known
class nngx::Shader
{
public:
    nngx::ShaderBinary* mBinary; // 0
    s32 mEntryIndex; // 4
    s32 mId; // 8
    s32 mType; // C
    s32 mAttachCount; // 10
    bool mIsDeleteRequested; // 14
    u8 unk15[0x3];
    nngx::Shader* mNext; // 18
};
