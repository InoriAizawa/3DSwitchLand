#pragma once

#include "Library/Nn/TextureUnit.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class Texture; } }
namespace nn { namespace gr { class TextureSubUnit; } }

// 0x24 bytes, as far as is known
class nn::gr::TextureSubUnit
{
public:
    u32* makeUnit1Command(u32* command, bool addsDummy); // 00337CDC
    u32* makeUnit2Command(u32* command, bool addsDummy); // 00337EE4

    nn::gr::TextureUnit mUnit; // 0
    u8 mIsEnabled; // 1C
    u8 mTexCoordSource; // 1D
    u8 unk1E[0x2];
    nn::gr::Texture* mTexture; // 20
};
