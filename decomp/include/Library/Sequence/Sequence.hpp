#pragma once

#include "Library/Nw/ShaderContext.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class MasterVolume;
struct S_001A3590_8;
struct S_001A3864_8;
struct S_001A3864_8_0;
struct S_001C760C_14;
struct S_001C760C_8;
struct S_001EC4AC;
struct S_0029F3AC__0;
class VolumeFader;
namespace al { class CommandListCache; }
namespace al { class ModelRenderer; }
namespace al { class ProjectionMatrixUpdater; }
namespace al { class ShaderSetter; }
namespace al { class ViewMatrixUpdater; }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class MaterialActivator; } }
namespace nw { namespace gfx { class MaterialHashCache; } }
namespace nw { namespace gfx { class RenderContext; } }
namespace nw { namespace gfx { class RenderContextDescription; } }
namespace nw { namespace gfx { class RenderTarget; } }
namespace nw { namespace gfx { class ResShader; } }
namespace nw { namespace gfx { class SceneEnvironmentDescription; } }
namespace nw { namespace gfx { class ShaderContext; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Camera; }
namespace sead { class Projection; }

// 0x4 bytes, as far as is known
struct S_001A3590_8
{
    VolumeFader* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001A3864_8
{
    S_001A3864_8_0* unk0; // 0
};

// 0x14 bytes, as far as is known
class nw::gfx::RenderContextDescription
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    nw::gfx::MaterialActivator* mMaterialActivator; // 10
};

// 0xc bytes, as far as is known
struct S_001C760C_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x298 bytes, as far as is known
struct S_001C760C_8
{
    u8 unk0[0x294];
    f32 unk294; // 294
};

// 0x18 bytes, as far as is known
struct S_001EC4AC
{
    u8 unk0[0x14];
    s8* unk14; // 14
};

// 0xc bytes, as far as is known
struct S_0029F3AC__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x60 bytes, as far as is known
class nw::gfx::SceneEnvironmentDescription
{
public:
    nw::os::IAllocator* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    nw::os::IAllocator* unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    nw::os::IAllocator* unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    nw::os::IAllocator* unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    S_0024D528_12C* unk40; // 40
    u8 unk44; // 44
    u8 unk45[0x3];
    nw::gfx::ShaderContext* unk48; // 48
    u8 unk4C; // 4C
    u8 unk4D[0x3];
    S_0024D528_12C* unk50; // 50
    u8 unk54; // 54
    u8 unk55[0x3];
    nw::gfx::ShaderContext* unk58; // 58
    u8 unk5C; // 5C
    u8 unk5D[0x3];
};

// Draws models with the common shader of ObjectData/Shader; what both eyes see alike comes from one of two recorded command lists, used by turns.
// 0x38 bytes, as far as is known
class al::ModelRenderer
{
public:
    ModelRenderer(); // 001C79F4
    void init(); // 001C7658
    void reset(); // 001C760C
    void createShaderSetters(); // 001C7570
    void startDraw(sead::Camera* camera, sead::Projection* projection); // 001C74B8
    void startRecord(sead::Camera* camera, sead::Projection* projection); // 00273534
    void drawCache(sead::Camera* camera, sead::Projection* projection); // 0024D0A4
    void beginRecordCache(); // 00251108
    void endRecordCache(); // 00251010

    nw::gfx::RenderContext* mRenderContext; // 0
    nw::gfx::RenderTarget* mRenderTarget; // 4
    nw::gfx::Camera* mCamera; // 8
    al::ProjectionMatrixUpdater* mProjectionUpdater; // C
    al::ViewMatrixUpdater* mViewUpdater; // 10
    u8 unk14[0x8];
    s32 mCacheIndex; // 1C
    al::CommandListCache* mCommandListCaches[2]; // 20
    S_0024D4E8_ unk28; // 28
    al::ShaderSetter* mShaderSetterAfterShadow; // 2C
    al::ShaderSetter* mShaderSetterAfterPlayerShadow; // 30
    u8 unk34[0x4];
};

// Moves a volume to a target in steps, and back again if nobody asks for it any more.
// 0x18 bytes, as far as is known
class VolumeFader
{
public:
    f32 mVolume; // 0
    f32 mTargetVolume; // 4
    s32 mStep; // 8
    f32 mRestoreVolume; // C
    s32 mRestoreStep; // 10
    s32 mHoldFrame; // 14
};

// 0xc bytes, as far as is known
struct S_001A3864_8_0
{
    u8 unk0[0x4];
    f32 unk4; // 4
    s32 unk8; // 8
};

// The volume of everything: a base volume times those of two faders.
// 0x14 bytes, as far as is known
class MasterVolume
{
public:
    MasterVolume(f32 volume); // 001A387C
    void update(); // 001A3728
    void reset(); // 001A35DC
    void fadeOut(s32 index, s32 step); // 001A3590
    void fadeOutAndRestore(s32 index, s32 step, s32 restoreStep); // 001A36E8
    bool isSilent(s32 index); // 002521D4
    void setVolume(s32 index, f32 volume); // 001A3864
    bool isFadeEnd(s32 index); // 0032DE5C
    void startFadeIn(s32 index, s32 step); // 001A36B0
    void startFadeOut(s32 index, s32 step); // 001A36CC

    sead::PtrArray<VolumeFader> mFaders; // 0
    f32 mBaseVolume; // C
    f32 mVolume; // 10
};

// The hashes of the material that is set, one for each part; what has not changed need not be sent again.
// 0x2c bytes, as far as is known
class nw::gfx::MaterialHashCache
{
public:
    void invalidate(u32 flags); // 0029EF80

    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

namespace rp { void pauseSoundSystemForSleep(); } // 001A6D38
namespace rp { void resumeSoundSystemFromSleep(); } // 001A6DFC
namespace rp { bool fadeOutSoundForHomeButton(); } // 001A6EC0
namespace rp { bool fadeOutSoundForPowerButton(); } // 001A6F10
namespace nn { namespace applet { void finishHomeButton(); } } // 00296384
namespace nn { namespace applet { void processHomeButtonAndWait(); } } // 002963A8
namespace nn { namespace applet { void processPowerButtonAndWait(); } } // 002964B4
namespace nn { namespace applet { bool isExpectedToReplySleepQuery(); } } // 002965F0
namespace nn { namespace applet { bool tryLockTransition(s32 transition); } } // 00296CC4
namespace nw { namespace gfx { nw::gfx::RenderContext* createRenderContext(nw::gfx::RenderContextDescription* description, nw::os::IAllocator* allocator); } } // 0029F3AC
namespace nw { namespace gfx { nw::gfx::MaterialActivator* createMaterialActivator(nw::os::IAllocator* allocator); } } // 002A7B54
namespace nw { namespace gfx { s32 setupShader(nw::gfx::ResShader** shader, nw::os::IAllocator* allocator); } } // 002ADFA0

extern s32 sNoHandle;
extern u8 sPendingHomeButtonState;
extern bool sIsWakeupToJumpHome;
extern u8 sSleepReplyState;
extern void* sLeaveCallback;
extern void* sLeaveCallbackArg;
extern void* sSetupBinaryShaderFunc;
extern void* sSetupReferenceShaderFunc;
