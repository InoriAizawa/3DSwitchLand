#pragma once

#include "Item/StockItem.hpp"
#include "Library/Collision/SphereMoveHitInfoSort.hpp"
#include "Library/Light/LightParam.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerHolderEntry;
struct S_001363E4_0;
struct S_001363E4_4;
struct S_00136430_4;
struct S_0013E20C;
struct S_00148CC0_4;
struct S_00148CC0_4_0;
struct S_001493B4_10;
struct S_00158C3C_;
struct S_00158C3C_0;
struct S_00158C3C__;
struct S_00158D58_10;
struct S_00158D58_4;
struct S_00158D58_8;
struct S_00158D58_C;
struct S_00158F74_C;
struct S_0015C9C8_30;
struct S_001809BC_0;
struct S_00187978__0;
struct S_001879D8_0;
struct S_001879D8_4;
struct S_0019A958_4;
struct S_0019AA50_4;
struct S_001BD5A0_4;
struct S_001BD5A0_4_8;
struct S_001BD5A0_84;
struct S_001BFD68_C;
struct S_001C21AC;
struct S_001C21AC___;
struct S_001C21AC____;
struct S_001C21AC____0;
struct S_001C21AC_____0;
struct S_001C32A0_C;
struct S_001C511C_8;
struct S_001C609C_28;
struct S_001C609C_4;
struct S_001C609C_8;
struct S_001C6408_14;
struct S_001C6408_24;
struct S_001C6408_464;
struct S_001C9664_C;
struct S_001CB4B0;
struct S_001CB4B0_4;
struct S_001CB4B0_4_0;
struct S_001CB4B0_4_0_0;
struct S_001CB500;
struct S_001CB500_0;
struct S_001CB548_4;
struct S_001CC074_0;
struct S_001CC074_8;
struct S_001CC074_8_0;
struct S_001CC1D8_0;
struct S_001CC1D8_8;
struct S_001CC30C_8;
struct S_001CC30C_8_0;
struct S_001CC394_8;
struct S_001CC440_8;
struct S_001CC9CC;
struct S_001CC9CC_C;
struct S_001D44D8_4;
struct S_001D4808_4;
struct S_001D9DF0;
struct S_001D9DF0_8;
struct S_001D9F08_24;
struct S_001D9F70_;
struct S_001D9F70_1C;
struct S_001D9F70_1C_0;
struct S_001D9F70_1C_0_8;
struct S_001D9F70_1C_0_8_0;
struct S_001D9F70_28;
struct S_001DA06C_24;
struct S_001DA06C_24_C;
struct S_001DCBDC_0;
struct S_001DDAC0_0;
struct S_001DDFC4_8;
struct S_001E1FD0_44;
struct S_001E203C_14;
struct S_001E203C_14_0;
struct S_001E203C_14_0_0;
struct S_001E203C_20;
struct S_001E203C_4;
struct S_001E203C_8;
struct S_001E2128_14;
struct S_001E2128_14_0;
struct S_001E2128_1C;
struct S_001E2128_20;
struct S_001E2128_28;
struct S_001E2128_2C;
struct S_001E2128_34;
struct S_001E2128_38;
struct S_001E2128_40;
struct S_001E2128_44;
struct S_001E2128_C;
struct S_001E2180_20;
struct S_001E2180_20_0;
struct S_001E2180_20_0_0;
struct S_001E36E4_0;
struct S_001E36E4_10;
struct S_001E36E4_10_0;
struct S_001E36E4_10_0_0;
struct S_001E36E4_1C;
struct S_001E36E4_4;
struct S_001E37D0_10;
struct S_001E37D0_18;
struct S_001E37D0_1C;
struct S_001E37D0_24;
struct S_001E37D0_28;
struct S_001E37D0_30;
struct S_001E37D0_34;
struct S_001E37D0_3C;
struct S_001E37D0_40;
struct S_001E37D0_8;
struct S_0022671C;
struct S_002511FC;
struct S_002512E8;
struct S_00251624;
struct S_00266F54_20;
struct S_00268FE0;
struct S_0027721C;
struct S_00277248_14;
struct S_00277248_20;
struct S_00277248_24_10;
struct S_002F292C;
struct S_00331234;
struct S_00331234_0;
class SoundSystem;
namespace al { class ActorFactory; }
namespace al { class ActorInitInfo; }
namespace al { class AreaLight; }
namespace al { class AreaObj; }
namespace al { class AreaObjCreatorEntry; }
namespace al { class AreaObjDirector; }
namespace al { class AreaObjGroup; }
namespace al { class BgmChangeAreaChecker; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmTrackState; }
namespace al { class ByamlIter; }
namespace al { class Camera; }
namespace al { class CameraAreaUpdater; }
namespace al { class CameraInterpole; }
namespace al { class CameraParamVision; }
namespace al { class CameraTicket; }
namespace al { class CameraTicketHolder; }
namespace al { class CameraTicketId; }
namespace al { class CameraWaver; }
namespace al { class EffectDataTable; }
namespace al { class EffectDrawer; }
namespace al { class EffectObjectInfo; }
namespace al { class EffectResourceInfo; }
namespace al { class EffectSystem; }
namespace al { class ExceptionCamera; }
namespace al { class ExecuteDirector; }
namespace al { class ExecuteOrder; }
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecutorListActorExecuteBase; }
namespace al { class ExecutorListActorModelDrawBase; }
namespace al { class ExecutorListFunctor; }
namespace al { class FontHolder; }
namespace al { class FunctorBase; }
namespace al { class ISceneObj; }
namespace al { class LayoutActor; }
namespace al { class LayoutCameraInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LayoutKit; }
namespace al { class LayoutStereoCamera; }
namespace al { class LayoutSystem; }
namespace al { class LightDirector; }
namespace al { class LightParam; }
namespace al { class LiveActor; }
namespace al { class LiveActorKit; }
namespace al { class MapLight; }
namespace al { class ProjTex1dMatrix; }
namespace al { class Resource; }
namespace al { class Scene; }
namespace al { class SceneCameraInfo; }
namespace al { class SceneObjHolder; }
namespace al { class Se; }
namespace al { class SeEmitterInfo; }
namespace al { class ShadowVolumeColor; }
namespace al { class SoundDirector; }
namespace al { class SoundLimiterList; }
namespace al { class SoundListener; }
namespace al { class SoundListenerList; }
namespace al { class SoundListenerPoser; }
namespace al { class SoundListenerTarget; }
namespace al { class SoundListenerUpdater; }
namespace al { class SphereMoveHitInfo; }
namespace al { class StageResourceKeeper; }
namespace nw { namespace eft { class Config; } }
namespace nw { namespace eft { class Renderer; } }
namespace nw { namespace eft { class System; } }
namespace nw { namespace gfx { class AmbientLight; } }
namespace nw { namespace gfx { class FragmentLight; } }
namespace nw { namespace gfx { class ResFragmentLight; } }
namespace sead { class DirectoryEntry; }
namespace sead { class FileDevice; }
namespace sead { class HeapMgr; }
namespace sead { class LookAtCamera; }
namespace sead { class Matrix44f; }
namespace sead { class PerspectiveProjection; }
namespace sead { class StereoCamera; }
namespace sead { class Viewport; }

// 0x4 bytes, as far as is known
struct S_0027721C
{
    u8 unk0[0x4];
};

// 0x7b bytes, as far as is known
struct S_00277248_14
{
    u8 unk0[0x78];
    u8 unk78; // 78
    u8 unk79; // 79
    u8 unk7A; // 7A
};

// 0x11 bytes, as far as is known
struct S_00277248_24_10
{
    u8 unk0[0x10];
    u8 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_001363E4_4
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0013E20C
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
class al::LayoutKit
{
public:
    LayoutKit(al::FontHolder* fontHolder); // 0027B328
    void createExecuteDirector(s32 maxLayoutNum); // 001CCA54
    void createLayoutCameraInfo(); // 002765E0
    void update(); // 0027B1B8
    void draw(const char* listName); // 0027B284
    void createExecutorListTable(); // 0027B2F4
    void createEffectSystem(); // 0024F47C
    void endInit(); // 0027B298
    void drawList(const char* tableName, const char* listName); // 003329C4

    al::LayoutCameraInfo* mLayoutCameraInfo; // 0
    al::FontHolder* mFontHolder; // 4
    al::ExecuteDirector* mExecuteDirector; // 8
    al::EffectSystem* mEffectSystem; // C
    s32 unk10; // 10
    al::LayoutSystem* mLayoutSystem; // 14
};

// 0x14 bytes, as far as is known
struct S_00148CC0_4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x34 bytes, as far as is known
struct S_00158C3C__
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_00158C3C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_001363E4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00158D58_4
{
    u8 unk0[0x4];
};

// 0x244 bytes, as far as is known
struct S_00158D58_C
{
    u8 unk0[0x34];
    sead::Matrix34f unk34; // 34
    u8 unk64[0x1e0];
};

// 0xc bytes, as far as is known
struct S_00158D58_10
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00158D58_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x34 bytes, as far as is known
struct S_00158F74_C
{
    s32 unk0; // 0
    sead::Matrix34f unk4; // 4
};

// The groups 0 and 1 are drawn with the 3D models, 2 and 3 with the layouts of the upper screen, 4 and 5 with those of the lower one.
// 0x10 bytes, as far as is known
class al::EffectSystem
{
public:
    EffectSystem(); // 0024F60C
    al::EffectObjectInfo* tryFindObjectInfo(const char* objectName); // 00178188
    void initResourceInfo(al::EffectResourceInfo* resourceInfo); // 00178084
    void init(); // 0024F4A0
    void registerExecutor(); // 001BFD68
    void drawGroup(const sead::Matrix44f& projection, const sead::Matrix34f& view, s32 groupIndex); // 00277038
    void finalize(); // 002E4BD4

    nw::eft::System* mSystem; // 0
    al::EffectDataTable* mDataTable; // 4
    s32 mGroupNum; // 8
    al::EffectDrawer** mDrawers; // C
};

// 0x4 bytes, as far as is known
class al::CameraAreaUpdater
{
public:
    CameraAreaUpdater(); // 00180A5C
    void init(); // 001809BC
    void update(); // 00180A08

    al::AreaObj* mCurrentArea; // 0
};

// 0x50 bytes, as far as is known
struct S_001809BC_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_00187978__0
{
    al::CameraTicket* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001879D8_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001879D8_0
{
    al::CameraTicket* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0019AA50_4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
class al::ExceptionCamera
{
public:
    ExceptionCamera(); // 001B6410
    void init(); // 001B63C0

    al::CameraTicket* mTicket; // 0
};

// 0x8 bytes, as far as is known
class al::SoundListenerUpdater
{
public:
    SoundListenerUpdater(); // 001BAB58
    void update(); // 001BAB30

    al::SoundListenerList* mListenerList; // 0
    al::SoundListenerTarget* mTarget; // 4
};

// 0xc bytes, as far as is known
struct S_0015C9C8_30
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_001BD5A0_84
{
    s32 unk0; // 0
    sead::SafeString unk4; // 4
    sead::SafeString unkC; // C
    sead::SafeString unk14; // 14
    sead::SafeString unk1C; // 1C
    u8 unk24[0x4];
};

// 0xc bytes, as far as is known
struct S_001BD5A0_4
{
    u8 unk0[0x8];
    S_001BD5A0_4_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001C21AC___
{
    S_001C21AC____0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C21AC____0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001C21AC____
{
    S_001C21AC_____0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C21AC_____0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001C609C_4
{
    u8 unk0[0x4];
    sead::SafeString unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001C609C_28
{
    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0xc bytes, as far as is known
struct S_001C6408_464
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_00277248_20
{
    S_00268FE0* unk0; // 0
    sead::PerspectiveProjection* unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_001C9664_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001CB4B0_4
{
    S_001CB4B0_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CB4B0_4_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001CB500
{
    S_001CB500_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001CB500_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001CB548_4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001CC074_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0x4 bytes, as far as is known
struct S_001CC074_8
{
    S_001CC074_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CC074_8_0
{
    const char* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CC1D8_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0x4 bytes, as far as is known
struct S_001CC1D8_8
{
    al::AreaObjGroup* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CC394_8
{
    al::AreaObjGroup* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CC440_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001CC9CC_C
{
    al::ExecuteTableHolderDraw* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_001C32A0_C
{
    al::ExecuteTableHolderDraw* unk0; // 0
    al::ExecuteTableHolderDraw* unk4; // 4
    al::ExecuteTableHolderDraw* unk8; // 8
    al::ExecuteTableHolderDraw* unkC; // C
    al::ExecuteTableHolderDraw* unk10; // 10
    al::ExecuteTableHolderDraw* unk14; // 14
    al::ExecuteTableHolderDraw* unk18; // 18
    al::ExecuteTableHolderDraw* unk1C; // 1C
    al::ExecuteTableHolderDraw* unk20; // 20
    al::ExecuteTableHolderDraw* unk24; // 24
};

// 0x10 bytes, as far as is known
class al::BgmChangeAreaChecker
{
public:
    BgmChangeAreaChecker(); // 001C9664
    void update(); // 001C95CC
    s32 getKindIndex(); // 001C9518
    s32 getFadeFrames(); // 001C9530
    s32 getPrevKindIndex(); // 001C94B0
    s32 getPrevFadeFrames(); // 001C9500
    bool isPrevArea(); // 001C94C8
    al::BgmTrackState* getTrackState(); // 001C9548

    al::AreaObj* mArea; // 0
    al::AreaObj* mPrevArea; // 4
    bool mIsChanged; // 8
    u8 unk9[0x3];
    al::BgmTrackState* mTrackState; // C
};

// 0x4 bytes, as far as is known
struct S_001D4808_4
{
    nw::eft::System* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D9DF0_8
{
    al::SeEmitterInfo* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001D9F70_1C_0
{
    u8 unk0[0x8];
    S_001D9F70_1C_0_8* unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_001D9F70_1C_0_8_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001D9F70_28
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_001DA06C_24
{
    u8 unk0[0x4];
    S_001DA06C_24* unk4; // 4
    al::Se* unk8; // 8
    S_001DA06C_24_C* unkC; // C
};

// 0xc bytes, as far as is known
struct S_001DDAC0_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001DDFC4_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E1FD0_44
{
    al::ExecutorListFunctor* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E203C_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E203C_20
{
    al::ExecutorListActorModelDrawBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E203C_14
{
    S_001E203C_14_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001E203C_14_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001E203C_8
{
    S_001E203C_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2180_20
{
    S_001E2180_20_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001E2180_20_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001E36E4_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E36E4_1C
{
    al::ExecutorListActorExecuteBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E36E4_10
{
    S_001E36E4_10_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001E36E4_10_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001E36E4_4
{
    S_001E36E4_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E37D0_3C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E37D0_30
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E37D0_24
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E37D0_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E37D0_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E37D0_40
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E37D0_34
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E37D0_28
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E37D0_1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E37D0_10
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00158C3C_
{
    S_0022671C* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// One line of the tables that say in which order everything in a scene is updated and drawn.
// 0x10 bytes, as far as is known
class al::ExecuteOrder
{
public:
    bool isType(const char* typeName); // 00242CBC

    const char* mListName; // 0
    const char* mTypeName; // 4
    s32 mMaxExecutorNum; // 8
    u8 unkC[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_40
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_34
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_28
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E2128_44
{
    S_001E2128_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2128_38
{
    S_001E2128_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2128_2C
{
    S_001E2128_14_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001E2128_14_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001E2128_20
{
    S_001E2128_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2128_14
{
    S_001E2128_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CC30C_8
{
    S_001CC30C_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CC30C_8_0
{
    const char* unk0; // 0
};

// 0x10 bytes, as far as is known
class nw::eft::Config
{
public:
    sead::Heap* mHeap; // 0
    sead::Heap* mDynamicHeap; // 4
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA; // A
    u8 unkB; // B
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE[0x2];
};

// 0x4 bytes, as far as is known
struct S_001BFD68_C
{
    al::EffectDrawer* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002511FC
{
    u8 unk0[0x4];
    sead::FileDevice* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002512E8
{
    u8 unk0[0x4];
    sead::FileDevice* unk4; // 4
};

// 0x44 bytes, as far as is known
class al::ActorFactory
{
public:
    ActorFactory(); // 00269024
    void* findCreator(const char* objectName); // 00268EA8

    al::Resource* mResource; // 0
    al::ByamlIter* mObjectClassIter; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x10 bytes, as far as is known
struct S_00331234_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class al::StageResourceKeeper
{
public:
    StageResourceKeeper(); // 001DCD18
    al::Resource* getResourceSound(); // 00274EDC
    al::Resource* getResourceMap(); // 00275040
    al::Resource* getResourceDesign(); // 0027550C
    void initAndLoadResource(const char* stageName, s32 scenario, sead::Heap* heap); // 001DCBDC

    al::Resource** mResources; // 0
};

// 0xc bytes, as far as is known
struct S_001DCBDC_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_002F292C
{
    u8 unk0[0x4];
    sead::ListNode* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001C511C_8
{
    S_00331234* unk0; // 0
};

// 0x10 bytes, as far as is known
class al::CameraTicketId
{
public:
    CameraTicketId(const al::CameraTicketId& other); // 001493C8
    CameraTicketId(const char* name, s32 placementCameraId, s32 kind, sead::Vector3f* trans); // 001493EC
    CameraTicketId(const al::ByamlIter& iter); // 001493F8
    bool isEqual(const al::CameraTicketId& other); // 00327AC8

    const char* mName; // 0
    s32 mPlacementCameraId; // 4
    s32 mKind; // 8
    sead::Vector3f* mTrans; // C
};

// 0x4 bytes, as far as is known
struct S_00148CC0_4
{
    S_00148CC0_4_0* unk0; // 0
};

// 0xc bytes, as far as is known
class al::CameraTicketHolder
{
public:
    CameraTicketHolder(s32 maxTicketNum); // 001879F0
    al::CameraTicket* find(const al::CameraTicketId& id); // 00187978
    void add(al::CameraTicket* ticket); // 001879D8
    al::CameraTicket* getTicket(s32 index); // 0032B988

    al::CameraTicket** mTickets; // 0
    s32 mTicketNum; // 4
    s32 mMaxTicketNum; // 8
};

// 0x14 bytes, as far as is known
class al::CameraInterpole
{
public:
    CameraInterpole(); // 00158F74
    void reset(); // 00158D58
    void start(s32 frameNum, al::Camera* camera, sead::LookAtCamera* startLookAtCamera, al::CameraParamVision* startVisionParam); // 00158C3C
    void update(sead::LookAtCamera* lookAtCamera); // 00158D68
    bool isActive(); // 00265C38

    s32 mFrameNum; // 0
    s32 mFrame; // 4
    al::CameraParamVision* mVisionParam; // 8
    sead::LookAtCamera* mStartLookAtCamera; // C
    al::CameraParamVision* mStartVisionParam; // 10
};

// Rocks the camera up and down inside a CameraWaveArea.
// 0x8 bytes, as far as is known
class al::CameraWaver
{
public:
    CameraWaver(); // 00159D68
    void update(sead::LookAtCamera* lookAtCamera); // 00159CB4

    s32 mFrame; // 0
    bool mIsEnable; // 4
    u8 unk5[0x3];
};

// 0xc bytes, as far as is known
class al::SceneObjHolder
{
public:
    SceneObjHolder(void* creator, s32 maxNum); // 001CB548
    void setObj(al::ISceneObj* sceneObj, s32 index); // 001CB4A4
    void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // 001CB4B0
    al::ISceneObj* create(s32 index); // 001CB500
    bool isExist(s32 index); // 00332850
    al::ISceneObj* getObj(s32 index); // 0033287C

    void* mCreator; // 0
    al::ISceneObj** mSceneObjs; // 4
    s32 mSceneObjNum; // 8
};

// 0xc bytes, as far as is known
struct S_001CB4B0
{
    u8 unk0[0x4];
    S_001CB4B0_4* unk4; // 4
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_0019A958_4
{
    al::CameraTicket* unk0; // 0
    al::CameraTicket* unk4; // 4
    al::CameraTicket* unk8; // 8
    al::CameraTicket* unkC; // C
    al::CameraTicket* unk10; // 10
};

// 0xcc bytes, as far as is known
struct S_001BD5A0_4_8
{
    u8 unk0[0xb4];
    s32 unkB4; // B4
    s32 unkB8; // B8
    s32 unkBC; // BC
    s32 unkC0; // C0
    u8 unkC4[0x4];
    s32 unkC8; // C8
};

// The matrix that lays a 1D texture over models by their height.
// 0x10 bytes, as far as is known
class al::ProjTex1dMatrix
{
public:
    sead::Matrix34f* mMatrix; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x3];
};

// 0x14 bytes, as far as is known
class al::SceneCameraInfo
{
public:
    SceneCameraInfo(); // 001BF8AC

    sead::LookAtCamera* mLookAtCamera; // 0
    sead::PerspectiveProjection* mProjection; // 4
    s32 unk8; // 8
    s32 unkC; // C
    sead::StereoCamera* mStereoCamera; // 10
};

// The groups are counted first, then given their buffers and sorted by name, so that a search can halve its way through them.
// 0x10 bytes, as far as is known
class al::AreaObjDirector
{
public:
    AreaObjDirector(); // 001CC4C0
    void createGroups(const al::ByamlIter& placementInfos); // 001CC1D8
    void createGroupBuffers(); // 001CC394
    void placeAreaObjs(const al::ByamlIter& placementInfos); // 001CC074
    bool isExistGroup(const char* name); // 001CC30C
    al::AreaObjGroup* getGroup(const char* name); // 003328A4
    al::AreaObj* findAreaObj(const char* name, const sead::Vector3f& position); // 0024C8F4
    void init(al::AreaObjCreatorEntry* entries, s32 entryNum, s32 unused); // 001CC440

    al::AreaObjCreatorEntry* mCreatorEntries; // 0
    s32 mCreatorEntryNum; // 4
    al::AreaObjGroup** mGroups; // 8
    s32 mGroupNum; // C
};

// What the ground under the shadow volumes is multiplied with.
// 0xc bytes, as far as is known
class al::ShadowVolumeColor
{
public:
    ShadowVolumeColor(); // 001CB640

    sead::Vector3f mColor; // 0
};

// 0x4 bytes, as far as is known
struct S_001C21AC
{
    s32* unk0; // 0
};

// 0x128 bytes, as far as is known
struct S_001C609C_8
{
    const char* unk0; // 0
    u8 unk4[0x124];
};

// 0x4 bytes, as far as is known
struct S_001C6408_14
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001C6408_24
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001CB4B0_4_0
{
    S_001CB4B0_4_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D44D8_4
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001D9F08_24
{
    u8 unk0[0x4];
    S_001D9F08_24* unk4; // 4
    al::Se* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D9F70_1C
{
    S_001D9F70_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D9F70_1C_0_8
{
    S_001D9F70_1C_0_8_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001DA06C_24_C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001E203C_14_0
{
    S_001E203C_14_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2180_20_0
{
    S_001E2180_20_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E36E4_10_0
{
    S_001E36E4_10_0_0* unk0; // 0
};

// 0x480 bytes, as far as is known
class al::LightDirector
{
public:
    LightDirector(); // 001C6408
    al::MapLight* findMapLight(const char* objectName); // 001C5D2C
    void registerMapLight(const char* objectName); // 001C5E20
    al::AreaLight* findAreaLight(const sead::Vector3f& position, s32* lightId); // 001C5F70
    void initStageLight(const al::ByamlIter& lightParam); // 001C609C
    void initAreaLightNameTable(const al::ByamlIter& iter); // 001C6124
    void initMapLightNameTable(const al::ByamlIter& iter); // 001C6184
    void initAreaLightIds(); // 001C61EC
    void setLight(al::LightParam* light); // 0024DC00
    void setBlackLight(); // 0024D660
    void setDefaultLight(const ActorLightType& lightType); // 0024DBAC
    void setLightParam(al::LightParam* param); // 00216C54
    void sendLight(); // 00191DF4

    al::AreaLight* mDefaultAreaLight; // 0
    al::MapLight* mDefaultMapLight; // 4
    al::AreaLight* mAreaLights; // 8
    s32 mMaxAreaLightNum; // C
    s32 mFirstAreaLightIndex; // 10
    s32 mAreaLightNum; // 14
    al::MapLight* mMapLights; // 18
    s32 mMaxMapLightNum; // 1C
    s32 mFirstMapLightIndex; // 20
    s32 mMapLightNum; // 24
    al::AreaLightId* mAreaLightIds; // 28
    s32 mMaxAreaLightIdNum; // 2C
    s32 mFirstAreaLightIdIndex; // 30
    s32 mAreaLightIdNum; // 34
    al::ByamlIter* mAreaLightNameIter; // 38
    al::MapLightObject* mMapLightObjects; // 3C
    s32 mMaxMapLightObjectNum; // 40
    s32 mFirstMapLightObjectIndex; // 44
    s32 mMapLightObjectNum; // 48
    al::MapLightObject unk4C[128]; // 4C
    al::ByamlIter* mMapLightObjectIter; // 44C
    al::LightParam* mActiveLight; // 450
    sead::Vector3f mActiveDirection; // 454
    f32 mActiveDirectionW; // 460
    nw::gfx::FragmentLight* mFragmentLight; // 464
    nw::gfx::ResFragmentLight* mResFragmentLight; // 468
    nw::gfx::AmbientLight* mAmbientLight; // 46C
    sead::Color4u8 mActiveConstantColor5; // 470
    al::LightParam* mBlackLight; // 474
    al::LightParam* mGameOverLight; // 478
    const char* mSpecialLightName; // 47C
};

// 0x8 bytes, as far as is known
struct S_001D9F70_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x40 bytes, as far as is known
struct S_00251624
{
    u8 unk0[0x10];
    S_002BB924_ unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_00266F54_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class PlayerHolderEntry
{
public:
    PlayerHolderEntry(al::LiveActor* player); // 00118E38

    al::LiveActor* mPlayer; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x3c bytes, as far as is known
struct S_00136430_4
{
    u8 unk0[0x38];
    S_00136430_4* unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_00331234
{
    S_00331234_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001493B4_10
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_001D9DF0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_001D9DF0_8* unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001CC9CC
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_001CC9CC_C* unkC; // C
};

// From where the 3D sound is heard; one of several posers works that out from the camera.
// 0x50 bytes, as far as is known
class al::SoundListener
{
public:
    SoundListener(s32 maxPoserNum); // 001C51D4
    void addPoser(al::SoundListenerPoser* poser); // 002416B8
    void setPoser(const sead::SafeString& name); // 001C511C
    al::SoundListenerPoser* getCurrentPoser(); // 00331234
    void limitSounds(al::SoundDirector* director); // 001D2388

    sead::PtrArray<al::SoundListenerPoser> mPosers; // 0
    s32 mPoserIndex; // C
    sead::Matrix34f mMatrix; // 10
    sead::Vector3f mCenter; // 40
    al::SoundLimiterList* mLimiterList; // 4C
};

// 0x1c bytes, as far as is known
class al::SeEmitterInfo
{
public:
    bool isExistOffset(); // 00334798

    const char* mName; // 0
    u8 unk4[0x4];
    const char* mJointName; // 8
    sead::Vector3f mOffset; // C
    u8 unk18[0x4];
};

namespace rp { void endMicLevelInput(); } // 00138AF4
namespace al { void createAreaObjGroups(const al::ByamlIter& allInfos); } // 00146944
namespace al { void placeAreaObjs(const al::ByamlIter& allInfos); } // 001469C0
namespace al { s32 getCameraTicketKind(const char* categoryName); } // 00148C74
namespace al { void startCameraInterpole(al::CameraTicket* ticket); } // 00148EBC
namespace al { al::CameraParamVision* getDefaultCameraParamVision(); } // 001493B4
al::BgmPlayParamList* getBgmPlayParamList(); // 0015C9B4
al::SceneObjHolder* createSceneObjHolder(); // 00166AC0
namespace al { void initLiveActorKit(al::LiveActorKit* kit); } // 0018917C
namespace al { al::EffectDataTable* getEffectDataTable(); } // 00189190
namespace al { void startCameraWithReset(al::CameraTicket* ticket); } // 0019A930
namespace al { void setSceneObj(al::ISceneObj* sceneObj, SceneObjId index); } // 001CB484
namespace al { bool isExistAreaObjGroup(const char* name); } // 001CC2F0
namespace al { void createAreaObjGroupBuffers(); } // 001CC380
namespace al { void registerExecutorFunctorDraw(const char* listName, const al::FunctorBase& functor); } // 001CC9A8
al::ProjTex1dMatrix* func_001E5B48(al::ProjTex1dMatrix* a0); // 001E5B48
namespace al { void finalizeMiiSystem(); } // 001EC464
namespace al { void adjustMapLightHeap(al::MapLight* lights, s32 hole, s32 num, al::MapLight value, void* isLess); } // 00204714
namespace al { void adjustAreaLightHeap(al::AreaLight* lights, s32 hole, s32 num, al::AreaLight value, void* isLess); } // 00204948
namespace al { s32 countExecuteOrder(al::ExecuteOrder* orders, s32 orderNum, const char* typeName); } // 00242CC4
void clearBoundTextures(); // 002511D8
namespace al { al::SoundListenerList* getSoundListenerList(); } // 00251614
SoundSystem* getSoundSystem(); // 00268E5C
namespace al { const char* setSoundListenerPoser(const char* name); } // 00269120
namespace al { al::LayoutSystem* getLayoutSystem(); } // 0026919C
namespace rp { al::FontHolder* getFontHolder(); } // 002691B4
namespace rp { void finalizeMiiSystem(); } // 00274478
void nngxUpdateState(s32 stateMask); // 002747B0
namespace rp { StockItem getStockItem(); } // 002748EC
namespace al { void initPlacementMap(al::Scene* scene, al::Resource* stageResource, const al::ActorInitInfo& info, const char* listName); } // 00274EE8
namespace al { al::ISceneObj* createSceneObj(SceneObjId index); } // 00276588
namespace rp { void createCameraShaker(sead::PerspectiveProjection* projection); } // 002765A0
namespace al { void initActorInitInfo(al::ActorInitInfo* info, const al::ByamlIter& placementInfo, al::LayoutInitInfo* layoutInitInfo, al::LiveActorKit* kit); } // 002765C8
namespace al { void initRandomSeed(u32 seed); } // 00276828
namespace rp { al::LayoutStereoCamera* getUpperLayoutCamera(al::LayoutKit* kit); } // 00276FD0
namespace al { sead::Viewport* getUpperViewport(); } // 002770B8
namespace rp { s32 getCurrentPlayerLeftNum(); } // 0027721C
namespace rp { bool tryKill(al::LayoutActor* actor); } // 00277220
namespace al { al::LiveActorKit* getLiveActorKit(); } // 00277248
namespace nw { namespace eft { void initRandomTables(sead::Heap* heap); } } // 002E4244
namespace nw { namespace eft { void initCosineTable(sead::Heap* heap); } } // 002E7374
void insertListNodeFirst(sead::ListImpl* list, sead::ListNode* node); // 002F292C
namespace al { void insertionSortAreaLight(al::AreaLight* begin, al::AreaLight* end, void* isLess); } // 0039E5B4
namespace al { void insertionSortMapLight(al::MapLight* begin, al::MapLight* end, void* isLess); } // 0039EA04
namespace al { void sortSphereMoveHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, s32 depthLimit, void* isLess); } // 0039EC94
namespace al { void sortAreaLight(al::AreaLight* begin, al::AreaLight* end, s32 depthLimit, void* isLess); } // 0039F3F4
namespace al { void sortMapLight(al::MapLight* begin, al::MapLight* end, s32 depthLimit, void* isLess); } // 0039FE34
namespace al { void insertAreaLight(al::AreaLight* last, const al::AreaLight& value, void* isLess); } // 003A0900

extern u8 data_003C9EF4[];
extern u8 data_003C9F30[];
extern u8 data_003C9F44[];
extern u8 data_003D5A2C[];
extern sead::HeapMgr* sHeapMgr;
extern u8 data_003E2B4C;
extern nw::eft::Renderer* sEmitterCalcRenderer;
extern f32* sEmitterCosineTable;
extern sead::Vector3f* sEmitterRandomDirections;
extern sead::DirectoryEntry sDirectoryEntries[512];
extern al::LightParam sDefaultPlayerLightParam;
extern al::LightParam sDefaultCharaLightParam;
extern al::LightParam sDefaultObjLightParam;
extern al::LightParam sDefaultMapLightParam;
extern sead::Matrix34f sIdentityMatrix34;
