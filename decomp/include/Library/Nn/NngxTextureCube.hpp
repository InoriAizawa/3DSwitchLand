#pragma once

#include "Library/Nn/Texture.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Types.hpp"

namespace nngx { class TextureCube; }

// 0x1cc bytes, as far as is known
class nngx::TextureCube : public nngx::Texture
{
public:
    nngx::TextureImage mImages[6]; // 34
};

namespace nngx { s32 updateTextureUnitCube(nngx::TextureCube* texture, s32 unit); } // 002114A8
namespace nngx { s32 convertToFloat24(f32 value); } // 00211B0C
