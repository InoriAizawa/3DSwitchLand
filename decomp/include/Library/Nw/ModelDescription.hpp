#pragma once

#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"

namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ModelDescription; } }

// 0x1c bytes, as far as is known
class nw::gfx::ModelDescription : public nw::gfx::SceneNodeDescription
{
public:
    MaterialBufferOption mBufferOption; // 10
    nw::gfx::Model* mSharedMaterialModel; // 14
    nw::gfx::Model* mSharedMeshNodeVisibilityModel; // 18
};
