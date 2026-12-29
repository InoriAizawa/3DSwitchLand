#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_002A8744___10;
namespace nw { namespace gfx { class ResFog; } }
namespace nw { namespace gfx { class ResFogUpdater; } }
namespace nw { namespace gfx { class ResVertexStream; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002A8744___10
{
    s32 unk0; // 0
};

// The type is one of FogType.
// 0x10 bytes, as far as is known
class nw::gfx::ResFogUpdater
{
public:
    u32 mType; // 0
    f32 mMinDepth; // 4
    f32 mMaxDepth; // 8
    f32 mDensity; // C
};

// 0xcc bytes, as far as is known
class nw::gfx::ResFog : public nw::gfx::ResTransformNode
{
public:
    f32 mColor[4]; // B4
    s32 mLookupTableOffset; // C4
    s32 mUpdaterOffset; // C8
};

namespace nw { namespace gfx { bool isNearlyEqual(f32 a, f32 b); } } // 0022E8A8
f32 expF(f32 x); // 0022E920
namespace nw { namespace gfx { void destroyResFog(nw::os::IAllocator* allocator, nw::gfx::ResFog* resource); } } // 0022EB50
namespace nw { namespace gfx { nw::gfx::ResFog* createResFog(nw::os::IAllocator* allocator, const char* name); } } // 002A8194
namespace nw { namespace gfx { void placeVertexStream(s32 bufferObject, nw::gfx::ResVertexStream* stream, s32 memoryArea); } } // 002A91BC

extern s32 data_003F1468;
