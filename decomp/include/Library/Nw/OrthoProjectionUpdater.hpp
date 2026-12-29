#pragma once

#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class OrthoProjectionUpdater; } }
namespace nw { namespace gfx { class ResOrthoProjectionUpdater; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Matrix44f; }

// 0x20 bytes, as far as is known
class nw::gfx::OrthoProjectionUpdater
{
public:
    virtual ~OrthoProjectionUpdater(); // 002A605C v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix); // 002A5DF0 v0C
    virtual nw::gfx::ResOrthoProjectionUpdater* getResource(); // 002A5D78 v10
    virtual nw::gfx::ResOrthoProjectionUpdater* getConstResource(); // 0033B434 v14
    virtual ProjectionUpdaterKind getKind(); // 0033B43C v18
    static nw::gfx::OrthoProjectionUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResOrthoProjectionUpdater* resource); // 002A5D80

    nw::os::IAllocator* mAllocator; // 4
    u8 mScreenPivot; // 8
    bool mIsResourceOwner; // 9
    u8 unkA[0x2];
    f32 mTextureScaleS; // C
    f32 mTextureScaleT; // 10
    f32 mTextureTranslateS; // 14
    f32 mTextureTranslateT; // 18
    nw::gfx::ResOrthoProjectionUpdater* mResource; // 1C
};
