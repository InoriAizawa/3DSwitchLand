#pragma once

#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_0022E5E0_;
struct S_0022E644;
struct S_002AD4A0;
struct S_002AD99C;
struct S_002AD99C_0_80;
struct S_002AD99C_0_80_0;
struct S_002ADA04;
struct S_002ADB44_;
struct S_002ADBD4;
struct S_002ADD98;
struct S_002ADF40;
struct S_002ADFF4;
struct S_002AE048;
struct S_002AE048_0_44;
struct S_002AE048_0_44_0;
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace eft { class GraphicsFileResource; } }
namespace nw { namespace gfx { class CommandBuffer; } }
namespace nw { namespace gfx { class ResFog; } }
namespace nw { namespace gfx { class ResFragmentLight; } }
namespace nw { namespace gfx { class ResGraphicsFile; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResMaterial; } }
namespace nw { namespace gfx { class ResMesh; } }
namespace nw { namespace gfx { class ResModel; } }
namespace nw { namespace gfx { class ResSeparateDataShape; } }
namespace nw { namespace gfx { class ResShader; } }
namespace nw { namespace gfx { class ResShaderProgram; } }
namespace nw { namespace gfx { class ResShape; } }
namespace nw { namespace gfx { class ResTexture; } }
namespace nw { namespace gfx { class ShaderBinaryInfo; } }
namespace nw { namespace os { class IAllocator; } }

// 0xd8 bytes, as far as is known
class nw::gfx::ResModel
{
public:
    s32 mTypeInfo; // 0
    u8 unk4[0x8];
    s32 mNameOffset; // C
    u8 unk10[0x18];
    s32 mAnimGroupNum; // 28
    s32 mAnimGroupsOffset; // 2C
    u8 unk30[0x84];
    s32 mMeshNum; // B4
    s32 mMeshesOffset; // B8
    s32 mMaterialNum; // BC
    s32 mMaterialsOffset; // C0
    s32 mShapeNum; // C4
    s32 mShapesOffset; // C8
    s32 mMeshNodeVisibilityNum; // CC
    s32 mMeshNodeVisibilitiesOffset; // D0
    bool mIsVisible; // D4
    u8 unkD5[0x3];
};

// 0x84 bytes, as far as is known
class nw::gfx::ResMesh
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 mShapeIndex; // 18
    s32 mMaterialIndex; // 1C
    u8 unk20[0x4];
    bool mIsVisible; // 24
    u8 mPriority; // 25
    s16 mMeshVisibilityIndex; // 26
    s32 mPrimitiveIndex; // 28
    u32 mFlags; // 2C
    u32 mVertexScaleCommand[12]; // 30
    void* mActivateCommand; // 60
    s32 mActivateCommandSize; // 64
    void* mDeactivateCommand; // 68
    s32 mDeactivateCommandSize; // 6C
    u8 unk70[0x10];
    nw::os::IAllocator* mCommandAllocator; // 80
};

// 0x4 bytes, as far as is known
struct S_0022E5E0_
{
    nw::gfx::ResTexture* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022E644
{
    nw::anim::ResAnim* unk0; // 0
};

// 0x4 bytes, as far as is known
class nw::gfx::ResGraphicsFile
{
public:
    void cleanup(); // 002AA6CC
    s32 setup(nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); // 002AA234

    nw::gfx::ResGraphicsFileData* mData; // 0
};

// 0x4 bytes, as far as is known
struct S_002AD4A0
{
    nw::gfx::ResFog* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AD99C
{
    nw::gfx::ResMesh* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002AD99C_0_80_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002ADA04
{
    nw::gfx::ResFragmentLight* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002ADB44_
{
    nw::gfx::ResFragmentLight* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002ADBD4
{
    nw::gfx::ResModel* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002ADD98
{
    nw::gfx::ResModel* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002ADF40
{
    nw::gfx::ResShape* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002ADFF4
{
    nw::gfx::ResShader* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AE048
{
    nw::gfx::ResShader* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002AE048_0_44_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002AD99C_0_80
{
    S_002AD99C_0_80_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AE048_0_44
{
    S_002AE048_0_44_0* unk0; // 0
};

// 80000002 is a shader with its binary at mDataOffset, 80000001 only a reference with the offset of another shader there.
// 0x48 bytes, as far as is known
class nw::gfx::ResShader
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x18];
    s32 mDataOffset; // 1C
    s32 mShaderKindNum; // 20
    u8 unk24[0x4];
    s32 mProgramNum; // 28
    s32 mProgramsOffset; // 2C
    s32 mShaderObjectNum; // 30
    s32 mShaderObjectsOffset; // 34
    void* mCommandCache; // 38
    s32 mCommandCacheSize; // 3C
    nw::gfx::ShaderBinaryInfo* mBinaryInfo; // 40
    nw::os::IAllocator* mAllocator; // 44
};

// 0x34 bytes
class nw::eft::GraphicsFileResource : public sead::DirectResource
{
public:
    SEAD_RTTI_OVERRIDE(nw::eft::GraphicsFileResource, sead::DirectResource);
    GraphicsFileResource(); // 002E00F0
    ~GraphicsFileResource(); // 002E014C
    virtual s32 getLoadDataAlignment(); // 0036E6F0 v10
    virtual void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap); // 002E00E8 v14

    nw::gfx::ResGraphicsFile mGraphicsFile; // 30
};

// 0x34 bytes, as far as is known
class nw::gfx::ResShape
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x14];
    u32 mFlags; // 18
    u8 unk1C[0x10];
    s32 mPrimitiveSetNum; // 2C
    s32 mPrimitiveSetsOffset; // 30
};

namespace nw { namespace gfx { void cleanupTexture(nw::gfx::ResTexture** texture); } } // 0022E5E0
namespace nw { namespace gfx { void cleanupAnim(nw::anim::ResAnim** anim); } } // 0022E644
namespace nw { namespace gfx { s32 setupMaterial(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002A9B98
namespace nw { namespace gfx { void cleanupFog(nw::gfx::ResFog** fog); } } // 002AD4A0
namespace nw { namespace gfx { s32 setupMesh(nw::gfx::ResMesh** mesh, nw::gfx::ResModel* model, nw::os::IAllocator* allocator); } } // 002AD4CC
namespace nw { namespace gfx { void cleanupMesh(nw::gfx::ResMesh** mesh); } } // 002AD99C
namespace nw { namespace gfx { s32 setupLight(nw::gfx::ResFragmentLight** light, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002ADA04
namespace nw { namespace gfx { void cleanupLight(nw::gfx::ResFragmentLight** light); } } // 002ADB44
namespace nw { namespace gfx { s32 setupModel(nw::gfx::ResModel** model, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002ADBD4
namespace nw { namespace gfx { void cleanupModel(nw::gfx::ResModel** model); } } // 002ADD98
namespace nw { namespace gfx { s32 setupShape(nw::gfx::ResShape** shape, nw::os::IAllocator* allocator); } } // 002ADED4
namespace nw { namespace gfx { void cleanupShape(nw::gfx::ResShape** shape); } } // 002ADF40
namespace nw { namespace gfx { s32 setupResolvedShader(nw::gfx::ResShader** shader, nw::os::IAllocator* allocator); } } // 002ADFF4
namespace nw { namespace gfx { void cleanupShader(nw::gfx::ResShader** shader); } } // 002AE048
namespace nw { namespace gfx { s32 makeVertexDeactivateCommand(nw::gfx::CommandBuffer* buffer, nw::gfx::ResSeparateDataShape* shape); } } // 002B3B58
namespace nw { namespace gfx { s32 getVertexActivateCommandSize(nw::gfx::ResSeparateDataShape* shape, nw::gfx::ResShaderProgram* shaderProgram); } } // 002B3D68
namespace nw { namespace gfx { s32 getVertexDeactivateCommandSize(nw::gfx::ResSeparateDataShape* shape); } } // 002B3DDC
namespace nw { namespace gfx { void makeVertexActivateCommand(nw::gfx::CommandBuffer* buffer, nw::gfx::ResSeparateDataShape* shape, nw::gfx::ResShaderProgram* shaderProgram); } } // 00392D58
