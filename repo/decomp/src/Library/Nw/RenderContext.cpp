#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/MaterialActivator.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/SceneEnvironment.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::RenderContext::~RenderContext()
{
    nw::gfx::MaterialActivator* materialActivator = mMaterialActivator;
    if (materialActivator && mIsMaterialActivatorOwner) {
        vcall<void>(materialActivator, 0x0);
        nw::os::IAllocator* allocator = materialActivator->mAllocator;
        vcall<void>(allocator, 0xC, (s32)materialActivator);
    }
    mSceneEnvironment.unk94 = mSceneEnvironment.unk90;
    nw::os::IAllocator* iAllocator = mSceneEnvironment.unk8C;
    if (iAllocator) {
        s32 v5 = mSceneEnvironment.unk90;
        if (v5 != 0) vcall<void>(iAllocator, 0xC, v5);
    }
    mSceneEnvironment.unk84 = mSceneEnvironment.unk80;
    nw::os::IAllocator* iAllocator2 = mSceneEnvironment.unk7C;
    if (iAllocator2) {
        s32 v8 = mSceneEnvironment.unk80;
        if (v8 != 0) vcall<void>(iAllocator2, 0xC, v8);
    }
    mSceneEnvironment.unk70 = mSceneEnvironment.unk6C;
    nw::os::IAllocator* iAllocator3 = mSceneEnvironment.unk68;
    if (iAllocator3) {
        s32 v11 = mSceneEnvironment.unk6C;
        if (v11 != 0) vcall<void>(iAllocator3, 0xC, v11);
    }
    mSceneEnvironment.unk28 = mSceneEnvironment.unk24;
    s32 v14 = mSceneEnvironment.unk20;
    if (v14 != 0) {
        S_002A28A4_24* s_002A28A4_24 = mSceneEnvironment.unk24;
        if (s_002A28A4_24) vcall<void>(v14, 0xC, (s32)s_002A28A4_24);
    }
    mSceneEnvironment.unk10 = (s32)mSceneEnvironment.unkC;
    nw::os::IAllocator* iAllocator4 = mSceneEnvironment.unk8;
    if (iAllocator4) {
        s32* p = mSceneEnvironment.unkC;
        if (p) vcall<void>(iAllocator4, 0xC, (s32)p);
    }
    nw::gfx::ShaderContext* shaderContext = mShaderContext;
    if (shaderContext && mIsShaderContextOwner) {
        shaderContext->vf00();
        nw::os::IAllocator* allocator2 = shaderContext->mAllocator;
        vcall<void>(allocator2, 0xC, (s32)shaderContext);
    }
}
