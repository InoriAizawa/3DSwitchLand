#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nngx { class Texture2D; }
namespace nngx { class TextureCube; }
namespace nngx { class TextureImage; }
namespace nngx { class VertexStateCollection; }

namespace nngx { void onDmaDone(); } // 0028AEE8
namespace nngx { void onRequestDone(); } // 0028AEEC
namespace nn { namespace gxlow { bool isVramShared(); } } // 0028AF98
namespace nngx { nngx::VertexStateCollection* createVertexStateCollection(); } // 0028AFA8
namespace nngx { void freeTextureImage(s32 memoryFlags, nngx::TextureImage* image); } // 0028B060
namespace nngx { void detachTextureImage(nngx::TextureImage* image); } // 0028B148
namespace nngx { nngx::TextureCube* createTextureCube(s32 id); } // 0028B1D8
namespace nngx { nngx::Texture2D* createTexture2D(s32 id); } // 0028B288
void __aeabi_memset(void* dst, u32 size, s32 value); // 0028B328
