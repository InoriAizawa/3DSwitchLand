#pragma once

#include "Library/Camera/Camera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AnimCamera; }
namespace al { class ByamlIter; }
namespace al { class Resource; }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class WorldMatrixUpdater; } }

// A camera that plays a camera animation of a model's archive, relative to a matrix.
// 0x5c bytes
class al::AnimCamera : public al::Camera
{
public:
    AnimCamera(const char* a1); // 001595E4
    virtual void load(al::ByamlIter* iter); // 001595E0 v00
    virtual void v3(); // 001593A4 v0C
    virtual void calc(); // 0015943C v18
    void initAnim(al::Resource* resource, const char* animName, sead::Matrix34f* baseMtx, f32 stereovisionDistance, f32 stereovisionDepth, f32 nearClipDistance, f32 farClipDistance); // 00159050
    f32 getAnimFrameMax(); // 003287D4

    al::Resource* mResource; // 4C
    nw::gfx::Camera* mGfxCamera; // 50
    nw::gfx::WorldMatrixUpdater* mWorldMatrixUpdater; // 54
    sead::Matrix34f* mBaseMtx; // 58
};
