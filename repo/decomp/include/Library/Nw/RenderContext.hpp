#pragma once

#include "Library/Nw/SceneEnvironment.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class MaterialActivator; } }
namespace nw { namespace gfx { class RenderContext; } }
namespace nw { namespace gfx { class RenderTarget; } }
namespace nw { namespace gfx { class ShaderContext; } }
namespace nw { namespace gfx { class ViewportRect; } }
namespace nw { namespace os { class IAllocator; } }

// The render target, the camera, the scene's lights and fogs, and what sends materials to the graphics chip.
// 0x140 bytes, as far as is known
class nw::gfx::RenderContext
{
public:
    virtual ~RenderContext(); // 0029FA04 v00
    void setCamera(nw::gfx::Camera* camera, bool isForce); // 0024D528
    void reset(); // 0024D60C
    void setRenderTarget(nw::gfx::RenderTarget* renderTarget); // 0025E7E4
    void setRenderTargetWithViewport(nw::gfx::RenderTarget* renderTarget, const nw::gfx::ViewportRect& viewport); // 0029F06C

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ShaderContext* mShaderContext; // 8
    bool mIsShaderContextOwner; // C
    u8 unkD[0xb];
    nw::gfx::RenderTarget* mRenderTarget; // 18
    u8 unk1C[0xc];
    nw::gfx::Camera* mCamera; // 28
    u8 unk2C[0x14];
    nw::gfx::SceneEnvironment mSceneEnvironment; // 40
    u8 unkF0[0x10];
    nw::gfx::MaterialHashCache mMaterialHashCache; // 100
    nw::gfx::MaterialActivator* mMaterialActivator; // 12C
    bool mIsMaterialActivatorOwner; // 130
    u8 unk131[0xf];
};
