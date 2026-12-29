#pragma once

#include "Types.hpp"

struct S_002AD424;
namespace nw { namespace gfx { class ResFog; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002AD424
{
    nw::gfx::ResFog* unk0; // 0
};

namespace nw { namespace gfx { s32 setupFog(nw::gfx::ResFog** fog, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002AD424
