#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/ResCamera/CameraProjectionUpdaterType.hpp"
#include "Library/Nw/ResCamera/CameraViewUpdaterType.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Types.hpp"

struct S_002B12C4_258;
struct S_002B12C4_258_0;
struct S_002B12C4_260;
struct S_002B12C4_260_0;
struct S_002B12C4_28;
struct S_002B12C4_28_1C;
struct S_002B17E4;
struct S_002B17E4_;
struct S_002B17E4_1C;
struct S_002B17E4_4;
struct S_002B17E4_4_0;
struct S_002B17E4_C;
struct S_002B17E4__;
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class CameraDynamicBuilder; } }
namespace nw { namespace gfx { class ProjectionUpdater; } }
namespace nw { namespace gfx { class ResCamera; } }
namespace nw { namespace gfx { class ViewUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002B12C4_28_1C
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
class nw::gfx::CameraDynamicBuilder
{
public:
    nw::gfx::Camera* create(nw::os::IAllocator* allocator); // 002B0920

    nw::gfx::SceneNodeDescription mDescription; // 0
    nw::gfx::ViewUpdater* mViewUpdater; // 10
    bool mIsViewUpdaterOwner; // 14
    u8 unk15[0x3];
    nw::gfx::ProjectionUpdater* mProjectionUpdater; // 18
    bool mIsProjectionUpdaterOwner; // 1C
    u8 unk1D[0x3];
};

// 0x20 bytes, as far as is known
struct S_002B17E4_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x14 bytes, as far as is known
struct S_002B17E4_1C
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_002B17E4_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_002B17E4__
{
    S_002B17E4* unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x8 bytes, as far as is known
struct S_002B17E4_
{
    S_002B17E4* unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x1c bytes, as far as is known
struct S_002B12C4_260_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_002B12C4_258_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x2c bytes, as far as is known
struct S_002B12C4_28
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_002B12C4_28_1C* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x20 bytes, as far as is known
struct S_002B17E4
{
    s32* unk0; // 0
    S_002B17E4_4* unk4; // 4
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA[0x2];
    S_002B17E4_C* unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    S_002B17E4_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_002B17E4_4
{
    S_002B17E4_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002B12C4_260
{
    S_002B12C4_260_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002B12C4_258
{
    S_002B12C4_258_0* unk0; // 0
};

// 0xc8 bytes, as far as is known
class nw::gfx::ResCamera : public nw::gfx::ResTransformNode
{
public:
    CameraViewUpdaterType mViewUpdaterType; // B4
    CameraProjectionUpdaterType mProjectionUpdaterType; // B8
    s32 mViewUpdaterOffset; // BC
    s32 mProjectionUpdaterOffset; // C0
    f32 mWScale; // C4
};

namespace nw { namespace gfx { void destroyClonedCamera(nw::os::IAllocator* allocator, nw::gfx::ResCamera* camera); } } // 002B0FA8
