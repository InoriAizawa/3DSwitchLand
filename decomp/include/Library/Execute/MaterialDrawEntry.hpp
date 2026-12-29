#pragma once


namespace al { class ActorLightCtrl; }
namespace al { class ActorMaterialCtrl; }
namespace al { class MaterialDrawEntry; }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ResMesh; } }

// One mesh of one actor; the light is sent only where it changes from the entry before.
// 0x14 bytes, as far as is known
class al::MaterialDrawEntry
{
public:
    nw::gfx::Model* mModel; // 0
    nw::gfx::ResMesh* mMesh; // 4
    al::ActorLightCtrl* mChangedLightCtrl; // 8
    al::ActorLightCtrl* mLightCtrl; // C
    al::ActorMaterialCtrl* mMaterialCtrl; // 10
};
