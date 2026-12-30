#pragma once

#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ProjectionMatrixUpdater; }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Matrix44f; }
namespace sead { class Projection; }

// Hands the matrix of one of sead's projections to nw::gfx.
// 0x2c bytes, as far as is known
class al::ProjectionMatrixUpdater
{
public:
    virtual void vf00(); // 002E39A4 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix); // 002E3968 v0C
    virtual void* getResource(); // 002E38F0 v10
    virtual void* getConstResource(); // 0036EA14 v14
    virtual ProjectionUpdaterKind getKind(); // 0036EA1C v18
    static al::ProjectionMatrixUpdater* create(nw::os::IAllocator* allocator, sead::Projection* projection); // 002E38F8

    nw::os::IAllocator* mAllocator; // 4
    bool mIsResourceOwner; // 8
    bool mIsDirty; // 9
    u8 unkA[0x2];
    sead::Vector2f mTextureScale; // C
    sead::Vector2f mTextureTranslate; // 14
    sead::Projection* mProjection; // 1C
    u32 mTypeInfo; // 20
    u8 unk24[0x8];
};
