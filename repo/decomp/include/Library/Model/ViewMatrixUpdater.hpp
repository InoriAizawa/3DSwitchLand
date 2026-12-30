#pragma once

#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ViewMatrixUpdater; }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Camera; }

// Hands the view matrix of one of sead's cameras to nw::gfx.
// 0x14 bytes, as far as is known
class al::ViewMatrixUpdater
{
public:
    virtual void vf00(); // 002E171C v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix34f* viewMatrix); // 002E1708 v0C
    virtual void* getResource(); // 002E16AC v10
    virtual void* getConstResource(); // 0036E76C v14
    virtual ViewUpdaterKind getKind(); // 0036E774 v18
    static al::ViewMatrixUpdater* create(nw::os::IAllocator* allocator, sead::Camera* camera); // 002E16B4

    nw::os::IAllocator* mAllocator; // 4
    bool mIsResourceOwner; // 8
    u8 unk9[0x3];
    sead::Camera* mCamera; // C
    u32 mTypeInfo; // 10
};
