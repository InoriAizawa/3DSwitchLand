#pragma once

#include "Types.hpp"

struct S_002A9DBC;
namespace nw { namespace gfx { class ResMaterial; } }
namespace nw { namespace gfx { class ResPrimitive; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002A9DBC
{
    nw::gfx::ResPrimitive* unk0; // 0
};

// mFlags: 1 the commands are written.
// 0x18 bytes, as far as is known
class nw::gfx::ResPrimitive
{
public:
    s32 mIndexStreamNum; // 0
    s32 mIndexStreamsOffset; // 4
    s32 mBufferObjectNum; // 8
    s32 mBufferObjectsOffset; // C
    u32 mFlags; // 10
    nw::os::IAllocator* mCommandAllocator; // 14
};

namespace nw { namespace gfx { void cleanupMaterial(nw::gfx::ResMaterial* material); } } // 002A9C94
namespace nw { namespace gfx { void writePrimitiveCommands(nw::gfx::ResPrimitive** primitive, bool isGeometryPrimitive); } } // 002A9DBC
