#pragma once

#include "Library/Nn/BufferState.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/ProgramState.hpp"

namespace nngx { class Context; }

// 0x2fdc bytes, as far as is known
class nngx::Context
{
public:
    nngx::ContextState mContextState; // 0
    nngx::FrameBufferState mFrameBufferState; // 758
    nngx::BufferState mBufferState; // 768
    nngx::ProgramState mProgramState; // FAC
    nngx::TextureState mTextureState; // 2720
    nngx::DirtyFlags mDirtyFlags; // 2FCC
};
