#pragma once

#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class PerspectiveProjectionUpdater; } }
namespace nw { namespace gfx { class ResPerspectiveProjectionUpdater; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Matrix44f; }

// Makes a camera's projection matrix, and the one that projects textures from it. mScreenPivot: how far the picture is turned for the screen (0 and 4 not at all).
// 0x20 bytes, as far as is known
class nw::gfx::PerspectiveProjectionUpdater
{
public:
    virtual ~PerspectiveProjectionUpdater(); // 002A7FD8 v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix); // 002A7DC4 v0C
    virtual nw::gfx::ResPerspectiveProjectionUpdater* getResource(); // 002A7C40 v10
    virtual nw::gfx::ResPerspectiveProjectionUpdater* getConstResource(); // 0033C7B8 v14
    virtual ProjectionUpdaterKind getKind(); // 0033C7C0 v18
    static nw::gfx::PerspectiveProjectionUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResPerspectiveProjectionUpdater* resource); // 002A7D54
    static nw::gfx::PerspectiveProjectionUpdater* createDynamic(nw::os::IAllocator* allocator); // 002A7C48

    nw::os::IAllocator* mAllocator; // 4
    u8 mScreenPivot; // 8
    bool mIsResourceOwner; // 9
    u8 unkA[0x2];
    f32 mTextureScaleS; // C
    f32 mTextureScaleT; // 10
    f32 mTextureTranslateS; // 14
    f32 mTextureTranslateT; // 18
    nw::gfx::ResPerspectiveProjectionUpdater* mResource; // 1C
};
