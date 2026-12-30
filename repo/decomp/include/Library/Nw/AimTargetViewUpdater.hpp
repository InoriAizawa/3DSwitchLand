#pragma once

#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AimTargetViewUpdater; } }
namespace nw { namespace gfx { class ResAimTargetViewUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// Makes the view matrix of a camera that looks at a point and can roll. mFlags of the resource: 1 the target turns with the parent, 2 it is seen from the camera's position.
// 0x10 bytes, as far as is known
class nw::gfx::AimTargetViewUpdater
{
public:
    virtual ~AimTargetViewUpdater(); // 002A5D28 v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position); // 002A5A54 v0C
    virtual nw::gfx::ResAimTargetViewUpdater* getResource(); // 002A5A00 v10
    virtual nw::gfx::ResAimTargetViewUpdater* getConstResource(); // 0033AD80 v14
    virtual ViewUpdaterKind getKind(); // 0033AD88 v18
    static nw::gfx::AimTargetViewUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResAimTargetViewUpdater* resource); // 002A5A08

    nw::os::IAllocator* mAllocator; // 4
    bool mIsResourceOwner; // 8
    u8 unk9[0x3];
    nw::gfx::ResAimTargetViewUpdater* mResource; // C
};
