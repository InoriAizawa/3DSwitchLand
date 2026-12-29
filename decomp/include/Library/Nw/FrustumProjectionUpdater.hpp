#pragma once

#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class FrustumProjectionUpdater; } }
namespace nw { namespace gfx { class ResFrustumProjectionUpdater; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Matrix44f; }

// 0x20 bytes, as far as is known
class nw::gfx::FrustumProjectionUpdater
{
public:
    virtual ~FrustumProjectionUpdater(); // 002A7B10 v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix); // 002A789C v0C
    virtual nw::gfx::ResFrustumProjectionUpdater* getResource(); // 002A7824 v10
    virtual nw::gfx::ResFrustumProjectionUpdater* getConstResource(); // 0033B9B8 v14
    virtual ProjectionUpdaterKind getKind(); // 0033B9C0 v18
    static nw::gfx::FrustumProjectionUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResFrustumProjectionUpdater* resource); // 002A782C

    nw::os::IAllocator* mAllocator; // 4
    u8 mScreenPivot; // 8
    bool mIsResourceOwner; // 9
    u8 unkA[0x2];
    f32 mTextureScaleS; // C
    f32 mTextureScaleT; // 10
    f32 mTextureTranslateS; // 14
    f32 mTextureTranslateT; // 18
    nw::gfx::ResFrustumProjectionUpdater* mResource; // 1C
};
