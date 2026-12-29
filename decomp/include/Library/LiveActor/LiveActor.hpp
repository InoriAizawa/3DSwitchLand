#pragma once

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/LiveActor/KeyPoseMoveType.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyCounter;
class PlayerFigureStatus;
class PlayerWearBox;
struct S_0010C378;
struct S_0010C378__34;
struct S_0010C378__4C;
struct S_0010C378__5C;
struct S_0010C378__8;
struct S_0010C378__9C;
struct S_00128E30_100;
struct S_00128E30_1C;
struct S_00128E30_24;
struct S_00128E30_28;
struct S_00128E30_40;
struct S_00128E30_68;
struct S_00128E30_68_0;
struct S_00128E30_68_0_0;
struct S_00128E30_68_4;
struct S_00128E30_68_4_0;
struct S_00128E30_74;
struct S_00129470;
struct S_00129724;
struct S_00167854_0;
struct S_00178188__4_4;
struct S_001B93C8;
struct S_001B93C8_8;
struct S_001B93C8_8_0;
struct S_001B93C8_8_0_C;
struct S_001BF0D4;
struct S_001BF138;
struct S_001BF138_0;
struct S_001BF2DC;
struct S_001BFAD8;
struct S_001BFAD8_8;
struct S_001BFB28;
struct S_001BFB28_8;
struct S_001BFB90;
struct S_001C2A04_10_8;
struct S_001C2F44_8;
struct S_001C34A0_;
struct S_001C34A0_4;
struct S_001C34A0_4_0;
struct S_001C34A0__98;
struct S_001C34A0__98_0;
struct S_001C34A0___10;
struct S_001C34A0___18;
struct S_001C36D4_18;
struct S_001C36D4_18_0;
struct S_001C36D4_18_0_0;
struct S_001C36D4_C;
struct S_001C36D4_C_28;
struct S_001C5A80_4;
struct S_001C5A80_4_0;
struct S_001C5A80_8;
struct S_001C5D2C;
struct S_001C5F70_;
struct S_001C8C4C_10;
struct S_001C8C4C_14;
struct S_001C8C4C_8;
struct S_001C90B4_14;
struct S_001C90B4_8;
struct S_001C918C_10;
struct S_001C918C_10_0;
struct S_001CA3B4;
struct S_001CA3C8_0;
struct S_001CABD0;
struct S_001CAC70;
struct S_001CAC8C;
struct S_001CAC8C_;
struct S_001CAC8C__0;
struct S_001CAC8C__0_0;
struct S_001CACAC;
struct S_001CAD24_8;
struct S_001CBF68_C;
struct S_001CCDE0;
struct S_001CCDE0_8;
struct S_001CCDE0_8_0;
struct S_001CCDE0_8_0_1C;
struct S_001CCDE0_8_0_1C_0;
struct S_001CCDE0_8_0_1C_0_28;
struct S_001CCDE0_8_0_28;
struct S_001CCDE0_8_0_28_0;
struct S_001CDAF4_C;
struct S_001CDC94;
struct S_001CDCB4_8;
struct S_001CDCEC;
struct S_001D2EA0;
struct S_001D2F60;
struct S_001D44C4_;
struct S_001D44C4__;
struct S_001DBC8C_4;
struct S_001DD5B8;
struct S_001DD5CC;
struct S_001DEE40_14;
struct S_001DEE40_4;
struct S_001E18A8_4;
struct S_001E1EF8_20;
struct S_001E2F7C_1C;
struct S_001E354C_1C;
struct S_001E5A98_0;
struct S_001E5A98_10;
struct S_001E5A98_C;
struct S_001E5E74;
struct S_001E5E74_;
struct S_001E5E74___0;
struct S_001E7408_;
struct S_001E7408_0;
struct S_001E7408_10;
struct S_001E8838;
struct S_001E8838_28;
struct S_001E9AD4_4;
struct S_001EA16C_4;
struct S_001EA3A4_20;
struct S_001EA3A4_4;
struct S_001EA898_1C;
struct S_001EA898_1DC;
struct S_001EA898_8;
struct S_001EA898_C;
struct S_001EAA2C;
struct S_001EB9F4;
struct S_001EBA40;
struct S_001EBA84_28;
struct S_001EBA84_28_0;
struct S_001EBDCC;
struct S_001EBDCC_14;
struct S_001EBDCC_24;
struct S_001EBDCC_4;
struct S_0023EF88_4;
struct S_002439F8_18;
struct S_00243C24_8;
struct S_0024B8F8;
struct S_0024B8F8_8;
struct S_0024C3F8;
struct S_0024C3F8_;
struct S_0024C3F8__;
struct S_0024C65C;
struct S_0024C69C;
struct S_0024C75C;
struct S_0024C854;
struct S_0024E560_0;
struct S_0024FE68;
struct S_002501DC;
struct S_00250550;
struct S_00252B14_0_4;
struct S_00252B14_0_8;
struct S_00258734_8;
struct S_0025F978;
struct S_0025FA38;
struct S_0025FA38_28;
struct S_0025FA38_28_0;
struct S_0025FA90;
struct S_00267080;
struct S_0026865C;
struct S_0026D9E4;
struct S_0026E770;
struct S_0026E7A4;
struct S_0026F5E4;
struct S_0026F620;
struct S_00270E3C;
struct S_00271D98_10;
struct S_00271D98_10_0;
struct S_00271DC4_1C;
struct S_00271DC4_1C_0;
struct S_00271DC4_1C_0_0;
struct S_00271DC4_C;
struct S_00271DC4_C_0;
struct S_00271DC4_C_0_10;
struct S_00271DC4_C_0_10_0;
struct S_00271DC4_C_0_10_0_0;
struct S_00271DC4_C_0_24;
struct S_00271DC4_C_0_34;
struct S_00271DC4_C_0_44;
struct S_00271DC4_C_0_44_0;
struct S_00271DC4_C_0_8;
struct S_0027240C;
struct S_0027240C_0;
struct S_0027264C;
struct S_00279FF8;
struct S_0027AFF0;
struct S_0027AFF0_;
struct S_0027B0B0;
struct S_0027B0B0_0;
struct S_0027B630;
struct S_0027B648;
struct S_0027FD40;
struct S_002D5AD0;
struct S_002D5AD0_0;
struct S_002D5AD0_8;
struct S_002D97DC;
struct S_00331470;
struct S_00331A7C_14;
struct S_00331F10;
struct S_00331F10_0;
struct S_00332A34;
struct S_00332A34_8;
struct S_00334594_24;
struct S_00334594_24_8;
struct S_00335FE4_0;
struct S_00336020_0;
struct S_00336FDC_4;
struct S_00336FDC_4_0;
struct S_00336FDC_4_0_8;
namespace al { class ActionAnimCtrl; }
namespace al { class ActionBgmCtrl; }
namespace al { class ActionBgmInfo; }
namespace al { class ActionEffectCtrl; }
namespace al { class ActionEffectInfo; }
namespace al { class ActionFlagCtrl; }
namespace al { class ActionFlagInfo; }
namespace al { class ActionPadAndCameraCtrl; }
namespace al { class ActionPadAndCameraInfo; }
namespace al { class ActionSeCtrl; }
namespace al { class ActorActionKeeper; }
namespace al { class ActorExecuteInfo; }
namespace al { class ActorHitReactionCtrl; }
namespace al { class ActorInitInfo; }
namespace al { class ActorLightCtrl; }
namespace al { class ActorMaterialCtrl; }
namespace al { class ActorParamHolder; }
namespace al { class ActorPoseKeeperBase; }
namespace al { class ActorSeInfo; }
namespace al { class AnimPlayerSimple; }
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class AudioKeeper; }
namespace al { class BgmDirector; }
namespace al { class BgmLinePlayer; }
namespace al { class ByamlIter; }
namespace al { class ClippingActorInfo; }
namespace al { class Collider; }
namespace al { class CollisionDirector; }
namespace al { class CollisionParts; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class CollisionPartsKeeperBase; }
namespace al { class Effect; }
namespace al { class EffectEmitter; }
namespace al { class EffectKeeper; }
namespace al { class EffectObjectInfo; }
namespace al { class ExecuteDirector; }
namespace al { class ExecuteRequestInfo; }
namespace al { class ExecuteRequestKeeper; }
namespace al { class ExecutorActorExecuteBase; }
namespace al { class ExecutorActorModelDrawBase; }
namespace al { class ExecutorListActorExecuteBase; }
namespace al { class ExecutorListActorModelDrawBase; }
namespace al { class FunctorBase; }
namespace al { class HitReactionInfo; }
namespace al { class HitSensor; }
namespace al { class HitSensorKeeper; }
namespace al { class KeyPose; }
namespace al { class KeyPoseKeeper; }
namespace al { class LightDirector; }
namespace al { class LightParam; }
namespace al { class LiveActor; }
namespace al { class LiveActorFlag; }
namespace al { class MapSoundCode; }
namespace al { class ModelKeeper; }
namespace al { class Nerve; }
namespace al { class NerveActionCtrl; }
namespace al { class NerveKeeper; }
namespace al { class NerveStateBase; }
namespace al { class NerveStateCtrl; }
namespace al { class NerveStateInfo; }
namespace al { class RailKeeper; }
namespace al { class Resource; }
namespace al { class SeActionHolder; }
namespace al { class SensorHitGroup; }
namespace al { class ShadowKeeper; }
namespace al { class SoundActionInfo; }
namespace al { class SoundProperty; }
namespace al { class SoundUserInfo; }
namespace al { class StageSwitchAccesser; }
namespace al { class StageSwitchKeeper; }
namespace al { class SubActorKeeper; }
namespace al { class TriangleFilterBase; }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }
namespace sead { class Color4f; }

// 0x38 bytes, as far as is known
struct S_00129724
{
    const char* unk0; // 0
    const char* unk4; // 4
    s32 unk8; // 8
    S_0027264C* unkC; // C
    al::Resource* unk10; // 10
    al::Resource* unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_001C34A0__98
{
    S_001C34A0__98_0* unk0; // 0
};

// 0x70 bytes, as far as is known
struct S_001C34A0__98_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
    u8 unk68[0x4];
    s32 unk6C; // 6C
};

// 0xb0 bytes, as far as is known
struct S_00128E30_74
{
    u8 unk0[0x40];
    PlayerFigureStatus* unk40; // 40
    u8 unk44[0x68];
    PlayerWearBox* unkAC; // AC
};

// 0x4 bytes, as far as is known
struct S_00271DC4_1C
{
    S_00271DC4_1C_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00271DC4_1C_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_001EAA2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
};

// 0x4 bytes, as far as is known
struct S_00178188__4_4
{
    al::EffectObjectInfo* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00128E30_68_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00128E30_68_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_001B93C8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001B93C8_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001B93C8_8
{
    S_001B93C8_8_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_001B93C8_8_0_C
{
    u8 unk0[0x10];
    const char* unk10; // 10
};

// 0x1770 bytes, as far as is known
struct S_00250550
{
    u8 unk0[0x1770];
};

// 0x10 bytes, as far as is known
struct S_001BF0D4
{
    u8 unk0[0x4];
    S_002501DC* unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001BF138
{
    S_001BF138_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001BF138_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x38 bytes, as far as is known
struct S_001BF2DC
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x2c];
    s32 unk34; // 34
};

// 0x14 bytes, as far as is known
struct S_001BFAD8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001BFAD8_8* unk8; // 8
    s32 unkC; // C
    u8 unk10[0x1];
    s8 unk11; // 11
    u8 unk12[0x2];
};

// 0x4 bytes, as far as is known
struct S_001BFAD8_8
{
    al::Effect* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001BFB28
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001BFB28_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001BFB28_8
{
    al::Effect* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BFB90
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C2A04_10_8
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_001C2F44_8
{
    u8 unk0[0x15];
    u8 unk15; // 15
    u8 unk16[0x2];
};

// 0x4 bytes, as far as is known
struct S_001C34A0___18
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C34A0___10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001C36D4_18
{
    S_001C36D4_18_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001C36D4_18_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001C5F70_
{
    s32 unk0; // 0
};

// 0x9 bytes, as far as is known
class al::LiveActorFlag
{
public:
    LiveActorFlag(); // 001C70F4

    bool mIsDead; // 0
    bool mIsClipped; // 1
    bool mIsInvalidClipping; // 2
    bool mIsDrawClipping; // 3
    u8 unk4; // 4
    bool mIsHideModel; // 5
    bool mIsCollideOff; // 6
    bool mIsHideShadow; // 7
    bool mIsValidMaterialCode; // 8
};

// 0x4 bytes, as far as is known
struct S_001C8C4C_10
{
    S_001C8C4C_14* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C8C4C_14
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001C8C4C_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001C90B4_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001C90B4_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001C918C_10_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001C918C_10
{
    S_001C918C_10_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00332A34
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_00332A34_8* unk8; // 8
};

// 0x4c bytes, as far as is known
struct S_0024C69C
{
    u8 unk0[0x40];
    sead::SafeString* unk40; // 40
    u8 unk44[0x4];
    u8 unk48; // 48
    u8 unk49[0x3];
};

// 0xc bytes, as far as is known
struct S_0025F978
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CA3B4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CAC70
{
    s32* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001CAC8C__0_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001CACAC
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CBF68_C
{
    al::SoundActionInfo* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001CCDE0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001CCDE0_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CCDE0_8
{
    S_001CCDE0_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CCDE0_8_0_1C
{
    S_001CCDE0_8_0_1C_0* unk0; // 0
};

// 0x55 bytes, as far as is known
struct S_001CCDE0_8_0_1C_0_28
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x34 bytes, as far as is known
struct S_001CCDE0_8_0_28_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
struct S_001CDAF4_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
};

// 0x14 bytes, as far as is known
struct S_001CDC94
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x3];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001CDCB4_8
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_001CDCEC
{
    u8 unk0[0x18];
    al::ExecutorActorModelDrawBase* unk18; // 18
};

// 0x1c bytes, as far as is known
class al::ActorExecuteInfo
{
public:
    ActorExecuteInfo(al::ExecuteRequestKeeper* requestKeeper); // 001CDCF4
    void setDrawer(al::ExecutorActorModelDrawBase* drawer); // 001CDCEC

    al::ExecuteRequestKeeper* mRequestKeeper; // 0
    s32 mUpdaterNum; // 4
    al::ExecutorActorExecuteBase* mUpdaters[4]; // 8
    al::ExecutorActorModelDrawBase* mDrawer; // 18
};

// 0xc bytes, as far as is known
struct S_001D2EA0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001D2F60
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x3];
    s32 unk10; // 10
    u8 unk14; // 14
    u8 unk15; // 15
    u8 unk16; // 16
    u8 unk17[0x1];
};

// 0x4 bytes, as far as is known
struct S_001D44C4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D44C4__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DBC8C_4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001DD5B8
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0xc bytes, as far as is known
struct S_001DD5CC
{
    s32 unk0; // 0
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
struct S_001DEE40_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E1EF8_20
{
    al::ExecutorListActorModelDrawBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E354C_1C
{
    al::ExecutorListActorExecuteBase* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E5A98_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E5A98_10
{
    al::ExecutorActorExecuteBase* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_001E5A98_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001E7408_10
{
    al::ExecutorActorModelDrawBase* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_001E7408_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_001CA3C8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001E8838
{
    u8 unk0[0x28];
    S_001E8838_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001E8838_28
{
    S_00129470* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E9AD4_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EA16C_4
{
    al::EffectEmitter* unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_001EA3A4_20
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// 0x4 bytes, as far as is known
struct S_001EA3A4_4
{
    al::EffectEmitter* unk0; // 0
};

// 0x24 bytes, as far as is known
class al::KeyPose
{
public:
    KeyPose(); // 001EA7E4
    void init(const al::ByamlIter& iter); // 001EA7A8

    sead::Quatf mQuat; // 0
    sead::Vector3f mTrans; // 10
    al::ByamlIter* mPlacementInfo; // 1C
    f32 unk20; // 20
};

// 0x3c bytes, as far as is known
struct S_001EBA84_28_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_00128E30_24
{
    S_00128E30_28* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00128E30_1C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0024B8F8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_0024B8F8_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0024B8F8_8
{
    S_001EB9F4* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0024C3F8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0024C3F8__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0024C3F8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x44 bytes, as far as is known
struct S_0024C65C
{
    u8 unk0[0x40];
    sead::SafeString* unk40; // 40
};

// 0x8 bytes, as far as is known
struct S_0024C854
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0024E560_0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002439F8_18
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// All that happens along with an actor's action (its animation): flags, effects, sounds, music, camera shakes. What an actor doesn't have a file for is NULL.
// 0x2c bytes, as far as is known
class al::ActorActionKeeper
{
public:
    void update(); // 001D2F88
    void init(); // 001D3140
    static al::ActorActionKeeper* tryCreate(al::LiveActor* actor, const char* modelName, const char* suffix, const char* hitReactionFileName); // 001D3154
    bool startActionWithAnim(const char* actionName); // 0024FDB0
    void startAction(const char* actionName); // 001D30BC

    al::LiveActor* mActor; // 0
    const char* mModelName; // 4
    al::ActionAnimCtrl* mAnimCtrl; // 8
    al::NerveActionCtrl* mNerveActionCtrl; // C
    al::ActionFlagCtrl* mFlagCtrl; // 10
    al::ActionEffectCtrl* mEffectCtrl; // 14
    al::ActionSeCtrl* mSeCtrl; // 18
    al::ActionBgmCtrl* mBgmCtrl; // 1C
    al::ActionPadAndCameraCtrl* mPadAndCameraCtrl; // 20
    al::ActorHitReactionCtrl* mHitReactionCtrl; // 24
    al::ActorParamHolder* mParamHolder; // 28
};

// 0x8 bytes, as far as is known
struct S_0024FE68
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001DEE40_14
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00252B14_0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00258734_8
{
    al::HitSensor* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0025FA38_28
{
    S_0025FA38_28_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_0025FA38_28_0
{
    u8 unk0[0x28];
    al::AnimPlayerSimple* unk28; // 28
};

// 0x10 bytes, as far as is known
struct S_00128E30_68
{
    S_00128E30_68_0* unk0; // 0
    S_00128E30_68_4* unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00267080
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026865C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010C378__5C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0026D9E4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0026E770
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0026E7A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x80 bytes, as far as is known
struct S_0026F5E4
{
    u8 unk0[0x7c];
    al::AreaObjGroup* mAreaObjGroup; // 7C
};

// 0xc bytes, as far as is known
struct S_00270E3C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00271D98_10_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C
{
    S_00271DC4_C_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_00271DC4_C_0_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C_0_24
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C_0_44
{
    S_00271DC4_C_0_44_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00271DC4_C_0_44_0
{
    u8 unk0[0x4];
    S_00271DC4_C_0_44_0* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C_0_10
{
    S_00271DC4_C_0_10_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00271DC4_C_0_10_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C_0_34
{
    sead::Matrix34f* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027240C
{
    S_0027240C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0027240C_0
{
    u8 unk0[0x8];
    nw::gfx::Model* unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_002D5AD0
{
    S_002D5AD0_0* unk0; // 0
    u8 unk4[0x4];
    S_002D5AD0_8* unk8; // 8
    u8 unkC[0xc];
    u8 unk18; // 18
    u8 unk19[0x3];
};

// 0x2c bytes, as far as is known
struct S_002D5AD0_8
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_00167854_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00279FF8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0027AFF0_
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027AFF0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027B630
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027B648
{
    sead::SafeString* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00331470
{
    u8 unk0[0x10];
};

// 0xc bytes, as far as is known
struct S_0027FD40
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001C34A0_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x28 bytes, as far as is known
struct S_002D5AD0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_0010C378__8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00331F10
{
    S_00331F10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00332A34_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E2F7C_1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00334594_24_8
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00335FE4_0
{
    u8 unk0[0x8];
};

// 0x28 bytes, as far as is known
struct S_00336020_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0xc bytes, as far as is known
struct S_00336FDC_4_0
{
    u8 unk0[0x8];
    S_00336FDC_4_0_8* unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001EA898_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x4];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_001EA898_1C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_0027B0B0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001EBDCC_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EBDCC_24
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EBDCC_14
{
    s32 unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_00128E30_40
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x738 bytes, as far as is known
struct S_0010C378__9C
{
    u8 unk0[0x694];
    s32 unk694; // 694
    u8 unk698[0x4];
    s32 unk69C; // 69C
    u8 unk6A0; // 6A0
    u8 unk6A1[0x3];
    s32 unk6A4; // 6A4
    s32 unk6A8; // 6A8
    u8 unk6AC[0x4];
    s32 unk6B0; // 6B0
    u8 unk6B4[0x4];
    s32 unk6B8; // 6B8
    u8 unk6BC; // 6BC
    u8 unk6BD[0x3];
    s32 unk6C0; // 6C0
    s32 unk6C4; // 6C4
    u8 unk6C8[0x6c];
    s32* unk734; // 734
};

// 0x48 bytes, as far as is known
struct S_001EBDCC
{
    s32* unk0; // 0
    S_001EBDCC_4* unk4; // 4
    f32* unk8; // 8
    u8 unkC[0x4];
    f32* unk10; // 10
    S_001EBDCC_14* unk14; // 14
    f32* unk18; // 18
    f32* unk1C; // 1C
    f32* unk20; // 20
    S_001EBDCC_24* unk24; // 24
    f32* unk28; // 28
    u8 unk2C[0x4];
    const char* unk30; // 30
    u8 unk34[0x11];
    u8 unk45; // 45
    u8 unk46[0x2];
};

// 0x58 bytes, as far as is known
struct S_0027B0B0
{
    S_0027B0B0_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x9c bytes, as far as is known
struct S_001C34A0_
{
    u8 unk0[0x98];
    S_001C34A0__98* unk98; // 98
};

// 0x4 bytes, as far as is known
struct S_00128E30_100
{
    s32* unk0; // 0
};

// 0x5c bytes, as far as is known
struct S_00271DC4_1C_0
{
    S_00271DC4_1C_0_0* unk0; // 0
    u8 unk4[0x34];
    f32 unk38; // 38
    s32 unk3C; // 3C
    u8 unk40[0x4];
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    u8 unk54[0x4];
    u8 unk58; // 58
    u8 unk59[0x3];
};

// 0x2c bytes, as far as is known
struct S_0025FA38
{
    u8 unk0[0x28];
    S_0025FA38_28* unk28; // 28
};

// 0x18 bytes, as far as is known
struct S_001B93C8_8_0
{
    u8 unk0[0xc];
    S_001B93C8_8_0_C* unkC; // C
    u8 unk10[0x4];
    sead::Matrix34f* unk14; // 14
};

// 0x150 bytes, as far as is known
struct S_001C36D4_C
{
    u8 unk0[0x28];
    S_001C36D4_C_28* unk28; // 28
    u8 unk2C[0x120];
    s32 unk14C; // 14C
};

// 0x2c bytes, as far as is known
struct S_001C36D4_C_28
{
    u8 unk0[0x1c];
    s32* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001C36D4_18_0
{
    S_001C36D4_18_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001C5A80_4
{
    S_001C5A80_4_0* unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_001C5A80_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x64 bytes, as far as is known
struct S_001C5D2C
{
    const char* unk0; // 0
    u8 unk4[0x60];
};

// 0x44 bytes, as far as is known
struct S_0024C75C
{
    u8 unk0[0x40];
    sead::SafeString* unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_001CAC8C_
{
    S_001CAC8C__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CAC8C__0
{
    S_001CAC8C__0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CAD24_8
{
    s32 unk0; // 0
};

// Those actions of an al::SoundUserInfo that an actor plays.
// 0x10 bytes, as far as is known
class al::SeActionHolder
{
public:
    SeActionHolder(al::SoundUserInfo* userInfo, const sead::SafeString& actionGroupName); // 001E2F7C
    al::SoundActionInfo* getActionInfo(s32 index); // 00335FD8
    al::MapSoundCode* tryFindMapSoundCode(const char* codeName); // 00335FF0
    bool isExistMapSoundCode(); // 00336020
    sead::PtrArrayImpl* getActionInfos(); // 00335FE4
    al::SoundActionInfo* tryFindActionInfo(const sead::SafeString& actionName); // 002501DC
    al::SoundProperty* tryFindSeProperty(s32 seId); // 002500D4

    al::SoundUserInfo* mUserInfo; // 0
    sead::PtrArray<al::SoundActionInfo> mActionInfos; // 4
};

// 0x2c bytes, as far as is known
struct S_001CCDE0_8_0
{
    u8 unk0[0x1a];
    u16 unk1A; // 1A
    S_001CCDE0_8_0_1C* unk1C; // 1C
    u8 unk20[0x8];
    S_001CCDE0_8_0_28* unk28; // 28
};

// 0x2c bytes, as far as is known
struct S_001CCDE0_8_0_1C_0
{
    u8 unk0[0x28];
    S_001CCDE0_8_0_1C_0_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001CCDE0_8_0_28
{
    S_001CCDE0_8_0_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_0010C378
{
    s32* unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x1c bytes, as far as is known
class al::ActionFlagCtrl
{
public:
    void updateFlags(); // 001C8C4C
    void startAction(const char* actionName); // 001C8FB0
    void update(f32 frame, f32 frameRate); // 001C90B4
    void init(); // 001C918C
    static al::ActionFlagCtrl* tryCreate(al::LiveActor* actor, const char* suffix); // 001C9424

    al::LiveActor* mActor; // 0
    const char* mSuffix; // 4
    al::HitSensorKeeper* mHitSensorKeeper; // 8
    s32 mInfoNum; // C
    al::ActionFlagInfo** mInfos; // 10
    al::ActionFlagInfo* mCurrentInfo; // 14
    bool mIsExistSensorFrame; // 18
    u8 unk19[0x3];
};

// 0xc bytes, as far as is known
class al::ActionBgmCtrl
{
public:
    void startAction(const char* actionName); // 001C2F44
    void update(f32 frame, f32 frameRate); // 001C2FCC
    static al::ActionBgmCtrl* tryCreate(al::LiveActor* actor); // 001C30B4

    const char* mActionName; // 0
    s32 mInfoNum; // 4
    al::ActionBgmInfo* mInfos; // 8
};

// Shakes the camera when an action comes to a frame; how much depends on how far away the actor is.
// 0x14 bytes, as far as is known
class al::ActionPadAndCameraCtrl
{
public:
    void startAction(const char* actionName); // 001E18A8
    static al::ActionPadAndCameraCtrl* tryCreate(al::LiveActor* actor, sead::Vector3f* transPtr); // 001E1BDC
    void update(f32 frame, f32 frameRate); // 001E1A34

    al::LiveActor* mActor; // 0
    sead::Vector3f* mTransPtr; // 4
    const char* mActionName; // 8
    s32 mInfoNum; // C
    al::ActionPadAndCameraInfo* mInfos; // 10
};

// 0xc bytes, as far as is known
class al::ActorHitReactionCtrl
{
public:
    ActorHitReactionCtrl(al::LiveActor* actor, const char* suffix, const char* fileName); // 001DD6C0
    static al::ActorHitReactionCtrl* tryCreate(al::LiveActor* actor, const char* suffix, const char* fileName); // 001DD5E8
    void startReaction(const char* reactionName, sead::Vector3f* pos, al::HitSensor* sensor, al::HitSensor* otherSensor); // 002492CC

    al::LiveActor* mActor; // 0
    s32 mInfoNum; // 4
    al::HitReactionInfo* mInfos; // 8
};

// 0x10 bytes, as far as is known
struct S_00128E30_28
{
    S_00128E30_28* unk0; // 0
    const char* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_001E18A8_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001E7408_
{
    u8 unk0[0x4];
};

// 0xe bytes, as far as is known
struct S_001C5A80_8
{
    u8 unk0[0xc];
    u8 unkC; // C
    u8 unkD; // D
};

// 0x4 bytes, as far as is known
struct S_001EA898_1DC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001EBA84_28
{
    S_001EBA84_28_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0023EF88_4
{
    nw::eft::EmitterSet* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00243C24_8
{
    al::ClippingActorInfo* unk0; // 0
};

// Hands a nerve over to a state object (an actor's jump, its blow-down and so on) while that nerve is on.
// 0x10 bytes, as far as is known
class al::NerveStateCtrl
{
public:
    NerveStateCtrl(s32 maxStateNum); // 001CAD24
    void startState(al::Nerve* nerve); // 001CABD0
    bool updateCurrentState(); // 001CAC8C
    void tryEndCurrentState(); // 001CAC34

    s32 mMaxStateNum; // 0
    s32 mStateNum; // 4
    al::NerveStateInfo* mStates; // 8
    al::NerveStateInfo* mCurrentState; // C
};

// 0x4 bytes, as far as is known
struct S_001CABD0
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
class al::ExecuteRequestInfo
{
public:
    s32 mMaxActorNum; // 0
    s32 mActorNum; // 4
    al::LiveActor** mActors; // 8
};

// 0x4 bytes, as far as is known
struct S_00252B14_0_4
{
    u8 unk0[0x4];
};

// 0x44 bytes, as far as is known
struct S_0010C378__4C
{
    u8 unk0[0x38];
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_00271D98_10
{
    S_00271D98_10_0* unk0; // 0
};

// 0x64 bytes, as far as is known
struct S_00271DC4_C_0
{
    u8 unk0[0x8];
    S_00271DC4_C_0_8* unk8; // 8
    u8 unkC[0x4];
    S_00271DC4_C_0_10* unk10; // 10
    u8 unk14[0x10];
    S_00271DC4_C_0_24* unk24; // 24
    u8 unk28[0xc];
    S_00271DC4_C_0_34* unk34; // 34
    u8 unk38[0xc];
    S_00271DC4_C_0_44* unk44; // 44
    u8 unk48[0x18];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_00271DC4_C_0_10_0
{
    S_00271DC4_C_0_10_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C34A0_4
{
    S_001C34A0_4_0* unk0; // 0
};

// 0x4c bytes, as far as is known
struct S_00331A7C_14
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x2cc bytes, as far as is known
struct S_00331F10_0
{
    u8 unk0[0x44];
    sead::Matrix34f unk44; // 44
    u8 unk74[0x258];
};

// 0xc bytes, as far as is known
struct S_00334594_24
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_00334594_24_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00336FDC_4
{
    S_00336FDC_4_0* unk0; // 0
};

// 0xe bytes, as far as is known
struct S_00336FDC_4_0_8
{
    u8 unk0[0xc];
    u8 unkC; // C
    u8 unkD; // D
};

// 0xc bytes, as far as is known
struct S_001EA898_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001E5E74___0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_0010C378__34
{
    u8 unk0[0x38];
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x1c bytes, as far as is known
struct S_0025FA90
{
    u8 unk0[0x8];
    al::BgmLinePlayer* unk8; // 8
    u8 unkC[0xc];
    u8 unk18; // 18
    u8 unk19[0x3];
};

// 0x14 bytes, as far as is known
class al::KeyPoseKeeper
{
public:
    KeyPoseKeeper(); // 001C5D08
    void init(const al::ActorInitInfo& info); // 001C5B00
    al::KeyPose* getCurrentKeyPose(); // 00249610
    al::KeyPose* getNextKeyPose(); // 0024B0E0
    al::KeyPose* getKeyPose(s32 index); // 00331470
    void next(); // 001C5BCC
    bool isLastKey(); // 00331480

    al::KeyPose* mKeyPoses; // 0
    s32 mKeyPoseNum; // 4
    s32 mCurrentIndex; // 8
    KeyPoseMoveType mMoveType; // C
    bool mIsForward; // 10
    bool mIsStop; // 11
    u8 unk12[0x2];
};

// 0x4 bytes, as far as is known
struct S_001E5E74
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E5E74_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00129470
{
    u8 unk0[0x8];
    nw::gfx::Model* unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_001EBA40
{
    u8 unk0[0x18];
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x4];
    al::SensorHitGroup* unk20; // 20
    u8 unk24; // 24
    u8 unk25; // 25
    u8 unk26[0x2];
};

// 0x28 bytes, as far as is known
struct S_001EB9F4
{
    u8 unk0[0x18];
    u16 unk18; // 18
    u16 unk1A; // 1A
    u8 unk1C[0x4];
    al::SensorHitGroup* unk20; // 20
    u8 unk24; // 24
    u8 unk25; // 25
    u8 unk26[0x2];
};

// 0x4 bytes, as far as is known
struct S_002D97DC
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001CAC8C
{
    u8 unk0[0xc];
    S_001CAC8C_* unkC; // C
};

// 0x58 bytes, as far as is known
struct S_00128E30_68_0
{
    S_00128E30_68_0_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x58 bytes, as far as is known
struct S_00128E30_68_4
{
    S_00128E30_68_4_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x5c bytes, as far as is known
struct S_0026F620
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
};

// 0x60 bytes
class al::LiveActor : public al::IUseNerve, public al::IUseEffectKeeper, public al::IUseAudioKeeper, public al::IUseStageSwitch
{
public:
    LiveActor(const char* actorName); // 0027FE94
    virtual al::NerveKeeper* getNerveKeeper(); // 003375EC v00
    virtual void init(const al::ActorInitInfo& info); // 001EBF20 v04
    virtual void initAfterPlacement(); // 001EBE5C v08
    virtual void appear(); // 0027FF68 v0C
    virtual void makeActorAppeared(); // 0027EA38 v10
    virtual void kill(); // 0027EBE8 v14
    virtual void makeActorDead(); // 0027D248 v18
    virtual void movement(); // 0026DF3C v1C
    virtual void calcAnim(); // 0025AA2C v20
    virtual al::StageSwitchKeeper* getStageSwitchKeeper(); // v24
    virtual void startClipped(); // 002795B8 v28
    virtual void endClipped(); // 002797EC v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001EBC58 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001EBC50 v34
    virtual sead::Matrix34f* getBaseMtx(); // 003375D4 v38
    virtual al::EffectKeeper* getEffectKeeper(); // 003375FC v3C
    virtual al::AudioKeeper* getAudioKeeper(); // 003375F4 v40
    virtual void initStageSwitchKeeper(); // v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual void control(); // 001EBF24 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void updateCollider(); // 001EBCE4 v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C
    void func_00148A50(); // 00148A50
    void func_00148A58(); // 00148A58
    void startNerveAction(); // 001E33F0
    void initCollider(s32 num, f32 radius, f32 offsetY); // 001EBC5C
    void initNerveKeeper(al::NerveKeeper* nerveKeeper); // 001EBDCC
    void initSubActorKeeper(al::SubActorKeeper* subActorKeeper); // 001EBE84
    void initActorMaterialCtrl(al::ActorMaterialCtrl* materialCtrl); // 001EBF18
    void initPoseKeeper(al::ActorPoseKeeperBase* poseKeeper); // 00244CE4
    void initRailKeeper(const al::ActorInitInfo& info); // 0027B630
    s32 func_00327AB8(); // 00327AB8

    const char* mActorName; // 10
    al::ActorPoseKeeperBase* mPoseKeeper; // 14
    al::ActorExecuteInfo* mActorExecuteInfo; // 18
    al::ActorActionKeeper* mActorActionKeeper; // 1C
    al::Collider* mCollider; // 20
    al::CollisionParts* mCollisionParts; // 24
    al::ModelKeeper* mModelKeeper; // 28
    al::NerveKeeper* mNerveKeeper; // 2C
    al::HitSensorKeeper* mHitSensorKeeper; // 30
    al::EffectKeeper* mEffectKeeper; // 34
    al::AudioKeeper* mAudioKeeper; // 38
    al::StageSwitchKeeper* mStageSwitchKeeper; // 3C
    al::RailKeeper* mRailKeeper; // 40
    al::ShadowKeeper* mShadowKeeper; // 44
    al::ActorLightCtrl* mActorLightCtrl; // 48
    al::ActorMaterialCtrl* mActorMaterialCtrl; // 4C
    al::SubActorKeeper* mSubActorKeeper; // 50
    al::LiveActorFlag mFlags; // 54
    u8 unk5D[0x3];
};

// 0x10 bytes, as far as is known
class al::ActionEffectCtrl
{
public:
    void update(f32 frame, f32 frameRate); // 001CDA40
    void startAction(const char* actionName); // 0024B710
    static al::ActionEffectCtrl* tryCreate(al::IUseEffectKeeper* user); // 001CDAF4

    al::IUseEffectKeeper* mUser; // 0
    const char* mActionName; // 4
    s32 mInfoNum; // 8
    al::ActionEffectInfo* mInfos; // C
};

namespace nn { namespace math { bool MTX34InvTranspose(sead::Matrix34f* out, sead::Matrix34f* mtx); } } // 0010C378
void* memset(void* destination, s32 value, u32 size); // 0010C89C
namespace al { void setModelMtxAndScale(al::LiveActor* actor, const sead::Matrix34f& mtx, const sead::Vector3f& scale); } // 0012906C
namespace rp { al::BgmDirector* getStageBgmCtrl(); } // 0015C950
namespace al { al::CollisionDirector* getCollisionDirector(); } // 001676D8
namespace al { al::CollisionPartsKeeperBase* getCollisionPartsKeeper(); } // 001676E8
s32 func_00167854(nw::gfx::Model* a0); // 00167854
namespace al { const char* getCollidedFloorSoundCodeName(al::LiveActor* actor); } // 0018B9B0
f32 func_0018B9D8(); // 0018B9D8
namespace alSubActorFunction { void trySyncDead(al::SubActorKeeper* keeper); } // 0018B9DC
namespace alSubActorFunction { void trySyncAlive(al::SubActorKeeper* keeper); } // 0018BA2C
namespace alSubActorFunction { void tryCalcAnim(al::SubActorKeeper* keeper); } // 0018BA7C
namespace alSubActorFunction { void tryMovement(al::SubActorKeeper* keeper); } // 0018BAE0
namespace alSubActorFunction { void trySyncClippingEnd(al::SubActorKeeper* keeper); } // 0018BB44
namespace alSubActorFunction { void trySyncClippingStart(al::SubActorKeeper* keeper); } // 0018BBBC
namespace alPlacementFunction { s32 getClippingGroupId(const al::ActorInitInfo& info); } // 00192760
namespace al { void holdSeWithParam(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 param); } // 001BF138
namespace al { void startSe(al::IUseAudioKeeper* user, const sead::SafeString& actionName); } // 001BF248
namespace al { void setEffectMaterialCode(al::IUseEffectKeeper* user, const char* materialCode); } // 001BFB90
namespace al { void tryKillEmitterAndParticleAll(al::IUseEffectKeeper* user); } // 001BFC40
namespace al { void updateShadow(al::LiveActor* actor); } // 001C0FA4
namespace al { void hideShadowKeeper(al::LiveActor* actor); } // 001C1F48
namespace al { al::AnimPlayerSimple* tryCreateMclAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator); } // 001C3A88
namespace al { al::AnimPlayerSimple* tryCreateMtpAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator); } // 001C3E14
namespace al { al::AnimPlayerSimple* tryCreateMtsAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator); } // 001C41A0
namespace al { al::AnimPlayerSimple* tryCreateVisAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator); } // 001C4E2C
namespace al { void initActorLight(al::LiveActor* actor, const al::ByamlIter& iter); } // 001CA5E0
namespace al { bool updateNerveState(al::IUseNerve* user); } // 001CAC70
namespace al { void initNerveState(al::IUseNerve* user, al::NerveStateBase* state, al::Nerve* nerve, const char* name); } // 001CACAC
namespace al { bool tryGetRailIter(al::ByamlIter* railIter, const al::ByamlIter& iter); } // 001CBF34
namespace al { void registerExecutorActor(al::LiveActor* actor, al::ExecuteDirector* director, const char* updateTableName, const char* drawTableName); } // 001CC808
namespace alSensorFunction { void clearHitSensors(al::LiveActor* actor); } // 001CCE68
namespace al { void syncCollisionMtx(al::LiveActor* actor, sead::Matrix34f* mtx); } // 001D2D3C
namespace al { bool tryGetByamlColor(sead::Color4f* color, const al::ByamlIter& iter, const char* key); } // 001D2DA8
namespace al { bool tryGetByamlIntV3f(sead::Vector3f* vector, const al::ByamlIter& iter, const char* key); } // 001D2EA0
namespace al { void writeCommandBufferSize(u32* command, u32 size); } // 001D2F54
namespace al { void splitStringAtColon(sead::SafeString* head, sead::SafeString* tail, const sead::SafeString& string); } // 001D7460
namespace al { s32 getAreaChildrenNum(const al::ByamlIter& iter); } // 001D79EC
namespace al { al::LightParam& getDefaultLightParam(); } // 001DB29C
namespace alClippingFunction { void addToClippingTarget(al::LiveActor* actor); } // 001DBEF4
namespace al { void setNearClipDistance(al::LiveActor* actor, f32 distance); } // 001DBF98
namespace alClippingFunction { void removeFromClippingTarget(al::LiveActor* actor); } // 001DC030
namespace al { al::RailKeeper* tryCreateRailKeeper(const al::ByamlIter& iter); } // 001DD48C
namespace al { void walkAndTurnToTarget(al::LiveActor* actor, const sead::Vector3f& target, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree); } // 001DD534
namespace al { bool tryGetByamlIntAndKeyByIndex(const char**key, s32* value, const al::ByamlIter& iter, s32 index); } // 001E5E74
namespace al { void initActorPlayerLight(al::LiveActor* actor); } // 001E63AC
namespace al { const char* getCollidedFloorMaterialCodeName(al::LiveActor* actor); } // 001E78AC
namespace al { void initActorModel(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter, const char* archivePath, s32 blendAnimMax, const char* animArchivePath); } // 001E7F74
namespace al { void initActorModelSilhouette(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* silhouetteArchivePath, const char* animArchivePath, al::LiveActor* original); } // 001E8838
f32 getBgmVolumeRate(s32 volumeType); // 001EA838
namespace al { void setColliderFilterTriangle(al::LiveActor* actor, al::TriangleFilterBase* filter); } // 001EAA2C
namespace al { void initNerve(al::LiveActor* actor, al::Nerve* nerve, s32 maxStates); } // 001EBD8C
namespace al { void initActorEffectKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* effectName); } // 001EBDD4
namespace al { void initMaterialProjTex1dRelTransY(al::LiveActor* actor, f32 offset, f32 heightScale); } // 001EBE8C
namespace al { void initActorByInitActorFile(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& actorName, const sead::SafeString& archivePath, const char* suffix); } // 002417E0
namespace al { al::Resource* findOrCreateResource(const sead::SafeString& path); } // 00243258
namespace al { void getAreaChildInfoByIndex(al::ByamlIter* child, const al::ByamlIter& iter, s32 index); } // 00243310
namespace al { bool isExistModelResourceYaml(al::LiveActor* actor, const char* name, const char* suffix); } // 00243A4C
namespace al { bool isExistResourceYaml(al::Resource* resource, const char* name, const char* suffix); } // 00243A5C
namespace al { const char* getMaterialCodeName(s32 floorCode, s32 materialCode); } // 00243B00
namespace al { u8* getAnimResourceYaml(al::LiveActor* actor, const char* name, const char* suffix); } // 0024B000
namespace al { u8* getResourceYaml(al::Resource* resource, const char* name, const char* suffix); } // 0024B05C
namespace alActorSystemFunction { void addToExecutorMovement(al::LiveActor* actor); } // 0024B930
namespace al { f32 getActionFrame(al::LiveActor* actor); } // 0024BA40
namespace al { f32 getAnimFrame(al::LiveActor* actor, ActionAnimType animType); } // 0024BA64
namespace al { al::LightDirector* getLightDirector(); } // 0024C3E8
namespace al { void lerpColor(sead::Color4f* out, const sead::Color4f& start, const sead::Color4f& end, f32 rate); } // 0024C3F8
namespace al { s32 getAreaObjArg3(al::AreaObj* areaObj); } // 0024C65C
namespace al { s32 getAreaObjArg7(al::AreaObj* areaObj); } // 0024C69C
namespace al { s32 getAreaObjArg6(al::AreaObj* areaObj); } // 0024C6DC
namespace al { s32 getAreaObjArg5(al::AreaObj* areaObj); } // 0024C71C
namespace al { s32 getAreaObjArg4(al::AreaObj* areaObj); } // 0024C75C
namespace al { bool isExistModel(al::LiveActor* actor); } // 0024C79C
namespace al { bool tryGetByamlS16(s16* value, const al::ByamlIter& iter, const char* key); } // 0024C7AC
namespace al { bool isEqualStringPtr(const char* a, const char* b); } // 0024C7E4
namespace al { void offStageSwitchA(al::IUseStageSwitch* user); } // 0024C80C
namespace al { al::LiveActor* getShadow(al::LiveActor* actor, const char* name); } // 0024CC8C
namespace al { bool isExistAnimResourceYaml(al::LiveActor* actor, const char* name, const char* suffix); } // 0024E660
namespace alAnimFunction { bool checkPass(f32 frame, f32 frameRate, f32 checkFrame); } // 0024E6C0
namespace al { void onStageSwitch(al::StageSwitchAccesser* accesser); } // 0024E6FC
namespace al { sead::Vector3f* getScalePtr(al::LiveActor* actor); } // 0024F1C4
namespace al { al::Resource* getModelResource(al::LiveActor* actor); } // 0024FB8C
namespace al { const char* createStringIfInStack(const char* string); } // 002504A0
namespace cfl { bool closeHiddenDatabase(); } // 002504EC
namespace cfl { u32 getHiddenDatabaseBufferSize(); } // 00250550
namespace cfl { CflResult openHiddenDatabase(void* buffer); } // 0025055C
namespace al { void initActorAudioKeeper(al::LiveActor* actor, const al::ActorSeInfo& info); } // 002506F4
namespace rp { sead::Vector3f& tryGetPlayerTrans(al::LiveActor* actor); } // 00250A74
namespace alActorSystemFunction { void addToExecutorDraw(al::LiveActor* actor); } // 00250F74
namespace alActorSystemFunction { void removeFromExecutorDraw(al::LiveActor* actor); } // 00250F8C
namespace al { void createFileNameBySuffix(sead::BufferedSafeString* fileName, const char* name, const char* suffix); } // 00250FA4
namespace alActorSystemFunction { void removeFromExecutorMovement(al::LiveActor* actor); } // 00252AFC
namespace al { void onStageSwitchB(al::IUseStageSwitch* user); } // 0025AA9C
namespace al { bool isValidStageSwitchB(al::IUseStageSwitch* user); } // 0025AAE4
namespace al { s32 checkStrikeSphereMovingReaction(const sead::Vector3f& position, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius); } // 0025C9F0
namespace al { void setColliderRadius(al::LiveActor* actor, f32 radius); } // 0025E504
namespace al { void validateShadow(al::LiveActor* actor); } // 0025F888
namespace al { bool listenStageSwitchOnOffA(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff); } // 0025F8B4
namespace al { void calcMtxScale(sead::Vector3f* scale, const sead::Matrix34f& mtx); } // 0025F978
namespace al { bool isMclAnimPlaying(al::LiveActor* actor, const char* animName); } // 0025FA38
void startBgm(const sead::SafeString& bgmName); // 0025FA60
namespace al { u8* getModelResourceYaml(al::LiveActor* actor, const char* name, const char* suffix); } // 002604F8
namespace al { void initExecutor(al::LiveActor* actor, const al::ActorInitInfo& info, const char* tableName); } // 0026279C
namespace al { bool isCollidedGround(al::LiveActor* actor); } // 00262B9C
namespace al { bool isCollidedWallVelocity(al::LiveActor* actor); } // 00262BC0
namespace al { bool isCollidedCeilingVelocity(al::LiveActor* actor); } // 00262C30
namespace rp { bool isPlayerPropellerRise(al::HitSensor* playerSensor); } // 00262CA0
namespace al { void showSilhouetteModel(al::LiveActor* actor); } // 00262CC0
namespace al { void startMtpAnim(al::LiveActor* actor, const char* animName); } // 00263574
namespace al { f32 getColliderRadius(al::LiveActor* actor); } // 00265EB8
namespace al { void copyPose(al::LiveActor* actor, al::LiveActor* source); } // 00266240
namespace al { void makeMtxSRT(sead::Matrix34f* mtx, al::LiveActor* actor); } // 00266EEC
namespace al { void initActorPoseTRSV(al::LiveActor* actor); } // 00266F2C
namespace al { bool isObjectName(const al::ByamlIter& iter, const char* objectName); } // 00267048
namespace al { void getLinksInfoByIndex(al::ByamlIter* linkIter, const al::ActorInitInfo& info, s32 index); } // 00267080
namespace al { void initChildActorWithArchiveNameNoPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix); } // 00267F24
namespace al { bool listenStageSwitchOnKill(al::IUseStageSwitch* user, const al::FunctorBase& onKill); } // 0026865C
namespace rp { bool isAllOtherMembersDead(EnemyCounter* group); } // 00268710
namespace rp { void popCountUpTimer(al::LiveActor* actor); } // 00268770
namespace al { void setMclAnimFrameAndStop(al::LiveActor* actor, f32 frame); } // 002687C8
namespace al { bool tryStartMclAnimIfExist(al::LiveActor* actor, const char* animName); } // 002687FC
namespace al { s32* getActorParamS32(al::LiveActor* actor, const char* name); } // 0026C9A0
namespace al { void attachToJointAndUpdate(al::LiveActor* actor, al::LiveActor* parent, const char* jointName); } // 0026D08C
namespace alLiveActorFunction { void calcAnimDirect(al::LiveActor* actor); } // 0026D0DC
namespace al { void initActorSeKeeper(al::LiveActor* actor, const sead::SafeString& userName, s32 maxSeNum, sead::Vector3f* transPtr, sead::Matrix34f* baseMtx); } // 0026D9E4
namespace al { void initActorShadow(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix); } // 0026DA4C
namespace al { void initActorPoseTRSV(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& rotate); } // 0026DAE0
namespace al { void updateHitSensors(al::LiveActor* actor); } // 0026E134
namespace al { void initActorActionKeeper(al::LiveActor* actor, const char* modelName, const char* suffix, const char* hitReactionFileName); } // 0026E49C
namespace al { void initActorModel(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* animArchivePath); } // 0026E4C0
namespace al { void setScale(al::LiveActor* actor, const sead::Vector3f& scale); } // 0026E770
s32 snprintf(const char* buffer, u32 size, const char* format, ...); // 0026E7B8
namespace al { void updatePoseRotate(al::LiveActor* actor, const sead::Vector3f& rotate); } // 0026E814
namespace al { al::AreaObjGroup* createLinkAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info, const char* linkName, const char* groupName, const char* areaName); } // 0026F408
namespace al { void initGroupClipping(al::LiveActor* actor, const al::ActorInitInfo& info, s32 maxActorNum); } // 0026F564
namespace al { void initActorClipping(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0026F5A0
namespace al { void initExecutorEnemyMovement(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0026F5C4
namespace rp { bool isPlayerInAreaObj(S_0026F5E4* areaHolder); } // 0026F5E4
namespace al { bool isInAreaObj(al::AreaObjGroup* group, const sead::Vector3f& position); } // 0026F604
namespace al { bool isNearZero(const sead::Vector3f& vector, f32 tolerance); } // 0026F714
namespace rp { bool isKuriboTowerChildPressed(al::LiveActor* child); } // 0026F740
namespace al { void showShadow(al::LiveActor* actor); } // 0026F74C
namespace al { void validateCollisionParts(al::LiveActor* actor); } // 0026FB14
namespace al { void updatePoseMtx(al::LiveActor* actor, sead::Matrix34f* mtx); } // 00270114
namespace al { bool isExistShadow(al::LiveActor* actor); } // 00270708
namespace al { void initActorSRT(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00270AA8
namespace al { void initActorPoseTFSV(al::LiveActor* actor); } // 00270B6C
namespace al { void setRotate(al::LiveActor* actor, const sead::Vector3f& rotate); } // 00270E3C
namespace al { void hideShadow(al::LiveActor* actor); } // 00270E60
namespace al { bool isExistRail(al::LiveActor* actor); } // 00270F8C
namespace al { bool tryReceiveMsgPushAndAddVelocity(al::LiveActor* actor, u32 msg, al::HitSensor* other, al::HitSensor* self, f32 power); } // 002714F8
namespace nn { namespace math { void MTX34MultScale(sead::Matrix34f* out, sead::Matrix34f* mtx, sead::Vector3f* scale); } } // 002723D8
namespace al { void setGfxModelWorldMtx(nw::gfx::Model* model, sead::Matrix34f* mtx); } // 00272418
namespace al { void sendMsgPushAndKillVelocityToTarget(al::LiveActor* actor, al::HitSensor* self, al::HitSensor* other); } // 00272C6C
namespace al { sead::Vector3f* getVelocityPtr(al::LiveActor* actor); } // 00272DB8
namespace al { sead::Vector3f& getActorVelocity(al::HitSensor* sensor); } // 00272DC8
namespace al { sead::Vector3f& getVelocity(al::LiveActor* actor); } // 00272DD0
namespace al { void setSyncRailToNearestPos(al::LiveActor* actor); } // 00273F74
namespace al { bool tryEmitEffect(al::IUseEffectKeeper* user, const char* effectName, sead::Vector3f* position); } // 00279924
namespace al { void setVelocityZero(al::LiveActor* actor); } // 00279FF8
namespace al { void setColliderFilterSpecialPurpose(al::LiveActor* actor, const char* specialPurpose); } // 0027A198
namespace al { void setVelocity(al::LiveActor* actor, const sead::Vector3f& velocity); } // 0027A1D0
namespace al { void startHitReaction(al::LiveActor* actor, const char* reactionName, sead::Vector3f* position); } // 0027A6CC
namespace al { void trySyncStageSwitchKill(al::LiveActor* actor); } // 0027AE34
namespace al { void hideModel(al::LiveActor* actor); } // 0027AE7C
namespace al { void startActionWithoutInteraction(al::LiveActor* actor, const char* actionName); } // 0027AED0
namespace al { void onCollide(al::LiveActor* actor); } // 0027AF00
namespace al { bool tryGetArg3(s32* arg, const al::ActorInitInfo& info); } // 0027AFF0
namespace al { f32 getSensorRadius(al::LiveActor* actor, const char* name); } // 0027B04C
namespace rp { void registerPopCoin(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info, s32 num); } // 0027B060
namespace al { f32* getActorParamF32(al::LiveActor* actor, const char* name); } // 0027B0D4
namespace al { void offCollide(al::LiveActor* actor); } // 0027B508
namespace al { bool isExistRail(const al::ActorInitInfo& info); } // 0027B648
namespace al { void initActor(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0027B688
namespace al { sead::Vector3f* getFrontPtr(al::LiveActor* actor); } // 0027C044
namespace al { void resetPosition(al::LiveActor* actor); } // 0027C054
namespace rp { void initItemCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num); } // 0027CF18
namespace al { bool trySyncStageSwitchAppear(al::LiveActor* actor); } // 0027FAB0
namespace al { void setClippingInfo(al::LiveActor* actor, sead::Vector3f* transPtr, f32 radius); } // 0027FD08
namespace al { void calcKeyMoveClippingInfo(sead::Vector3f* center, f32* radius, al::KeyPoseKeeper* keeper, f32 margin); } // 0027FD40
namespace al { al::KeyPoseKeeper* createKeyPoseKeeper(const al::ActorInitInfo& info); } // 0027FE5C
namespace al { void initActorWithArchiveName(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix); } // 002801D8
namespace al { void initActorPoseTQSV(al::LiveActor* actor); } // 00280588
namespace al { s32 getMatAnimNum(S_001C34A0_* resModel); } // 002D582C
void func_002D5AD0(S_002D5AD0* a0, sead::Matrix34f* a1); // 002D5AD0
f32 func_0036E6F8(); // 0036E6F8
namespace al { f32 modf(f32 x, f32 y); } // 00377ED8

extern u8 data_003D5EAC[];
extern u8 data_003D7ABC[];
extern u8 data_003D9100[];
extern u8 data_003DA510[];
extern nw::ut::internal::RuntimeTypeInfo sSkeletalModelTypeInfo;
extern const char* sFloorCodeNames[25];
