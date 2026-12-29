#pragma once

#include "Types.hpp"

namespace nngx { class FrameBufferAttachment; }
namespace nngx { class TextureImage; }

// 0x10 bytes, as far as is known
class nngx::FrameBufferAttachment
{
public:
    s32 mType; // 0
    s32 mId; // 4
    s32 mTextureTarget; // 8
    nngx::TextureImage* mImage; // C
};
