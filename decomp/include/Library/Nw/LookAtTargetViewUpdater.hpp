#pragma once

#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class LookAtTargetViewUpdater; } }
namespace nw { namespace gfx { class ResLookAtTargetViewUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// Makes the view matrix of a camera with a target and an upward vector. mFlags of the resource: 1 the upward vector turns with the parent, 2 the target does, 4 the target is seen from the camera's position.
// 0x10 bytes, as far as is known
class nw::gfx::LookAtTargetViewUpdater
{
public:
    virtual ~LookAtTargetViewUpdater(); // 002A6E0C v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position); // 002A6C2C v0C
    virtual nw::gfx::ResLookAtTargetViewUpdater* getResource(); // 002A6AF8 v10
    virtual nw::gfx::ResLookAtTargetViewUpdater* getConstResource(); // 0033B99C v14
    virtual ViewUpdaterKind getKind(); // 0033B9A4 v18
    static nw::gfx::LookAtTargetViewUpdater* create(nw::os::IAllocator* allocator, nw::gfx::ResLookAtTargetViewUpdater* resource); // 002A6BE0
    static nw::gfx::LookAtTargetViewUpdater* createDynamic(nw::os::IAllocator* allocator); // 002A6B00

    nw::os::IAllocator* mAllocator; // 4
    bool mIsResourceOwner; // 8
    u8 unk9[0x3];
    nw::gfx::ResLookAtTargetViewUpdater* mResource; // C
};
