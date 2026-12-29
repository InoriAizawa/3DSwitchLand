#pragma once

#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResRotateViewUpdater; } }
namespace nw { namespace gfx { class RotateViewUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// Makes the view matrix of a camera that is turned by angles. mFlags of the resource: 1 the angles are seen from the parent.
// 0x10 bytes, as far as is known
class nw::gfx::RotateViewUpdater
{
public:
    virtual ~RotateViewUpdater(); // 002A3FB0 v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position); // 002A3C3C v0C
    virtual nw::gfx::ResRotateViewUpdater* getResource(); // 002A3BE8 v10
    virtual nw::gfx::ResRotateViewUpdater* getConstResource(); // 0033A8F4 v14
    virtual ViewUpdaterKind getKind(); // 0033A8FC v18
    static nw::gfx::RotateViewUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResRotateViewUpdater* resource); // 002A3BF0

    nw::os::IAllocator* mAllocator; // 4
    bool mIsResourceOwner; // 8
    u8 unk9[0x3];
    nw::gfx::ResRotateViewUpdater* mResource; // C
};
