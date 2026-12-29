#pragma once

#include "Library/Nw/AnimObjectType.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResMaterialAnimMember; } }
namespace nw { namespace gfx { class Material; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ResMaterialData; } }
namespace nw { namespace gfx { class ResShaderProgram; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// The real nw::gfx::Material (the name sits on a struct): a material of a model, with copies of the parts that change.
// 0x58 bytes, as far as is known
class nw::gfx::Material
{
public:
    Material(nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* original, s32 bufferNum, nw::gfx::Model* ownerModel); // 002B3338
    virtual ~Material(); // 002B33F8 v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CADC v08
    nw::gfx::ResMaterialData* getPart(MaterialBufferOption part); // 0022DF88
    s32 createBuffers(nw::os::IAllocator* allocator); // 002B1EBC
    bool isAnimTargetBuffered(AnimObjectType objectType); // 0022E2C0
    void* getAnimTarget(nw::anim::ResMaterialAnimMember** member, nw::gfx::ResMaterialData* material); // 0022E1FC
    static nw::gfx::Material* create(nw::gfx::ResMaterialData* original, s32 bufferNum, nw::gfx::Model* ownerModel, nw::os::IAllocator* allocator); // 002B31D0

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResMaterialData* mOriginal; // 8
    nw::os::IAllocator* mBuffersAllocator; // C
    nw::gfx::ResMaterialData** mBuffersBegin; // 10
    nw::gfx::ResMaterialData** mBuffersEnd; // 14
    u32 mBuffersCapacity; // 18
    nw::gfx::Model* mOwnerModel; // 1C
    nw::gfx::ResShaderProgram* mShaderProgram; // 20
    s32 mBufferNum; // 24
    nw::gfx::ResMaterialData* mShaderParameter; // 28
    nw::gfx::ResMaterialData* mShadingParameter; // 2C
    nw::gfx::ResMaterialData* mMaterialColor; // 30
    nw::gfx::ResMaterialData* mRasterization; // 34
    nw::gfx::ResMaterialData* mTextureCoordinator; // 38
    nw::gfx::ResMaterialData* mTextureMapper; // 3C
    nw::gfx::ResMaterialData* mFragmentLighting; // 40
    nw::gfx::ResMaterialData* mFragmentLightingTable; // 44
    nw::gfx::ResMaterialData* mTextureCombiner; // 48
    nw::gfx::ResMaterialData* mAlphaTest; // 4C
    nw::gfx::ResMaterialData* mFragmentOperation; // 50
    nw::gfx::ResMaterialData* mSceneEnvironment; // 54
};
