#pragma once

#include "Item/ItemType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterMarioNrvFlash;
class DemoSceneObjHolder;
class EnemyStateBlowDownParam;
class EnemyStatePressDownParam;
class KillerGenerator;
class KinokoPoisonNrvPopUpFront;
struct S_0011C000;
struct S_0011C000_18;
struct S_0011C000_4;
struct S_0011C658;
struct S_0012D174;
struct S_001BC898;
struct S_001C1EE0;
struct S_001C32C4_0;
struct S_001C32C4_28;
struct S_001C32C4_28_0;
struct S_001C32D4_18;
struct S_001C32D4_18_0;
struct S_001C32D4_C;
struct S_001C32D4_C_28;
struct S_001C32D4_C_28_1C;
struct S_001C32D4_C_28_1C_0;
struct S_001C32D4_C_28_1C_0_0;
struct S_001C8314_10;
struct S_001CB794_;
struct S_001CB794_C;
struct S_001CCDA8;
struct S_001CCDA8_8;
struct S_001CCEDC_8;
struct S_001CD38C_4;
struct S_001D21A8_0;
struct S_001D2BF0_28;
struct S_001D2BF0_28_0;
struct S_001D2CE0_28;
struct S_001D2CE0_28_0;
struct S_001D41F8_10_8;
struct S_001D41F8_10_C;
struct S_001D41F8_4;
struct S_001D41F8_4_0;
struct S_001DFB3C;
struct S_001EBDCC;
struct S_00218948;
struct S_00218948_0;
struct S_00227148;
struct S_00227148_8;
struct S_00227148_8_38;
struct S_00227148_8_38_0;
struct S_002276D0;
struct S_0022813C;
struct S_0022813C_4;
struct S_0022813C_4_64;
struct S_0022813C_4_64_0;
struct S_002428D0_4;
struct S_002428D0_4_0;
struct S_002428D0_8;
struct S_002428D0_C;
struct S_002429DC_10;
struct S_002429DC_4;
struct S_0024EDEC;
struct S_0024EDEC_8;
struct S_0025F9DC;
struct S_0026724C;
struct S_0026813C;
struct S_002693D0;
struct S_0026945C;
struct S_0026C680;
struct S_0026C680_;
struct S_0026E73C;
struct S_00273BCC;
struct S_002742FC;
struct S_0027A4D0;
struct S_0027AC70;
struct S_0027AC70_0;
struct S_0027C138;
struct S_0027D118;
struct S_0027D118_0;
struct S_0027D614;
struct S_0027ED24_0;
struct S_0027F38C;
struct S_0027F38C_;
struct S_0027F3C8;
struct S_002922D8_28;
struct S_002922D8_28_0;
struct S_00332A74;
class SnowCoverNrvBreak;
namespace al { class ActionAnimInfo; }
namespace al { class ActorInitInfo; }
namespace al { class ActorParamHolder; }
namespace al { class ActorParamInfo; }
namespace al { class AnimPlayerMat; }
namespace al { class AnimPlayerSimple; }
namespace al { class AudioKeeper; }
namespace al { class BreakModel; }
namespace al { class ByamlIter; }
namespace al { class CameraTicket; }
namespace al { class CollisionPartsFilterBase; }
namespace al { class FunctorBase; }
namespace al { class HitSensor; }
namespace al { class IUseAudioKeeper; }
namespace al { class IUseNerve; }
namespace al { class IUseStageSwitch; }
namespace al { class JointLookAtController; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }
namespace al { class Nerve; }
namespace al { class NerveAction; }
namespace al { class NerveActionCtrl; }
namespace al { class NerveStateBase; }
namespace al { class PartsModel; }
namespace al { class Plane; }
namespace al { class Rail; }
namespace al { class RailRider; }
namespace al { class Se; }
namespace al { class Segment; }
namespace al { class SubActorInfo; }
namespace al { class SubActorKeeper; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }
namespace al { class Triangle; }
namespace al { class TriangleFilterBase; }
namespace alNerveFunction { class NerveActionCollector; }
namespace nn { namespace math { class MTX33; } }

// 0xc bytes, as far as is known
struct S_001C1EE0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x2bc bytes, as far as is known
struct S_0011C000
{
    S_0025F9DC* unk0; // 0
    S_0011C000_4* unk4; // 4
    f32* unk8; // 8
    f32* unkC; // C
    u8 unk10[0x8];
    S_0011C000_18* unk18; // 18
    u8 unk1C[0x18];
    sead::Matrix34f unk34; // 34
    u8 unk64[0x254];
    f32 unk2B8; // 2B8
};

// 0x10 bytes, as far as is known
struct S_00273BCC
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0012D174
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026E73C
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
class al::Plane
{
public:
    sead::Vector3f mNormal; // 0
    f32 mDistance; // C
};

// 0x4 bytes, as far as is known
struct S_0011C000_18
{
    S_001EBDCC* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001C32C4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// How an enemy flies away before it bursts: after mDownStep, or at a wall after mWallDownStep.
// 0x1c bytes, as far as is known
class EnemyStateBlowDownParam
{
public:
    EnemyStateBlowDownParam(); // 00279B1C

    f32 mGravity; // 0
    f32 mAirFriction; // 4
    f32 mGroundFriction; // 8
    f32 mVelocityH; // C
    f32 mVelocityUp; // 10
    s32 mDownStep; // 14
    s32 mWallDownStep; // 18
};

// 0x1c bytes, as far as is known
struct S_0027D118_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x28 bytes, as far as is known
struct S_001C32D4_C_28_1C_0_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_001C8314_10
{
    al::ActionAnimInfo* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CB794_C
{
    S_001CB794_* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001CB794_
{
    S_001BC898* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001CCDA8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001CCDA8_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CCDA8_8
{
    al::HitSensor* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CCEDC_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class al::ActorParamHolder
{
public:
    static al::ActorParamHolder* tryCreate(al::LiveActor* actor); // 001CDD14
    s32* getParamS32(const char* name); // 00332B94
    f32* getParamF32(const char* name); // 00332B28
    void* findParam(const char* paramName); // 00332C00

    s32 mParamNum; // 0
    al::ActorParamInfo* mParams; // 4
};

// 0x4 bytes, as far as is known
struct S_001D2BF0_28
{
    S_001D2BF0_28_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_001D2BF0_28_0
{
    u8 unk0[0x24];
    al::AnimPlayerMat* unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_001D2CE0_28
{
    S_001D2CE0_28_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_001D2CE0_28_0
{
    u8 unk0[0x34];
    al::AnimPlayerSimple* unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_001D41F8_10_8
{
    S_001D41F8_10_C* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001D41F8_4_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x30 bytes, as far as is known
struct S_001DFB3C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    u8 unk20[0xc];
    s32 unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_00218948_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00227148
{
    u8 unk0[0x8];
    S_00227148_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00227148_8_38
{
    S_00227148_8_38_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0022813C
{
    u8 unk0[0x4];
    S_0022813C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0022813C_4_64
{
    S_0022813C_4_64_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002428D0_4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002428D0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002428D0_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C32C4_28
{
    S_001C32C4_28_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_001C32C4_28_0
{
    u8 unk0[0x30];
    al::AnimPlayerSimple* unk30; // 30
};

// 0xc bytes, as far as is known
struct S_0024EDEC
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_0024EDEC_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0024EDEC_8
{
    al::HitSensor* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026724C
{
    sead::SafeString* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026813C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002693D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026C680_
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026C680
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001D21A8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002742FC
{
    sead::SafeString* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0027A4D0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0027AC70
{
    S_0027AC70_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0027AC70_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0027D614
{
    s32* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0027ED24_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_0027F38C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_0027F38C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0027F3C8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002922D8_28
{
    S_002922D8_28_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002922D8_28_0
{
    u8 unk0[0x30];
    al::AnimPlayerSimple* unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_001C32D4_18
{
    S_001C32D4_18_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001CD38C_4
{
    S_00332A74* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0026945C
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s8 unk8; // 8
    u8 unk9[0x3];
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0011C000_4
{
    s32 unk0; // 0
};

// 0x55 bytes, as far as is known
struct S_0011C658
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x4 bytes, as far as is known
struct S_0027D118
{
    S_0027D118_0* unk0; // 0
};

// 0x28 bytes, as far as is known
class al::RailRider
{
public:
    RailRider(al::Rail* rail); // 001EC120
    void moveToNearestRail(const sead::Vector3f& pos); // 00242A3C
    void move(); // 00260FBC
    bool isReachedEdge(); // 00260E90
    void setCoord(f32 coord); // 00260F08
    void moveToRailStart(); // 001EC0EC
    bool isReachedStart(); // 003376E4
    void moveToRailEnd(); // 0023E7BC
    bool isReachedEnd(); // 0033769C
    void reverse(); // 0024FE50
    bool isReachedGoal(); // 00337610

    al::Rail* mRail; // 0
    sead::Vector3f mPosition; // 4
    sead::Vector3f mDirection; // 10
    f32 mCoord; // 1C
    f32 mSpeed; // 20
    bool mIsGoingToEnd; // 24
    u8 unk25[0x3];
};

// 0x4 bytes, as far as is known
struct S_001C32D4_C_28_1C_0
{
    S_001C32D4_C_28_1C_0_0* unk0; // 0
};

// 0x150 bytes, as far as is known
struct S_001C32D4_C
{
    u8 unk0[0x28];
    S_001C32D4_C_28* unk28; // 28
    u8 unk2C[0x120];
    s32 unk14C; // 14C
};

// 0x2c bytes, as far as is known
struct S_001C32D4_C_28
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_001C32D4_C_28_1C* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001C32D4_C_28_1C
{
    S_001C32D4_18_0* unk0; // 0
};

// 0x10 bytes, as far as is known
class al::SubActorKeeper
{
public:
    SubActorKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum); // 001CB794
    static al::SubActorKeeper* create(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum); // 001CB71C
    void registerSubActor(al::LiveActor* actor, u32 syncType); // 001CB6C8

    al::LiveActor* mHostActor; // 0
    s32 mMaxSubActorNum; // 4
    s32 mSubActorNum; // 8
    al::SubActorInfo** mSubActors; // C
};

// 0x4 bytes, as far as is known
struct S_001D41F8_10_C
{
    S_001D41F8_10_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D41F8_4
{
    S_001D41F8_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00218948
{
    S_00218948_0* unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_00227148_8
{
    u8 unk0[0x30];
    s32 unk30; // 30
    u8 unk34[0x4];
    S_00227148_8_38* unk38; // 38
};

// 0xc bytes, as far as is known
struct S_00227148_8_38_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x55 bytes, as far as is known
struct S_002276D0
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x68 bytes, as far as is known
struct S_0022813C_4
{
    u8 unk0[0x5c];
    s32 unk5C; // 5C
    u8 unk60[0x4];
    S_0022813C_4_64* unk64; // 64
};

// 0xc bytes, as far as is known
struct S_0022813C_4_64_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002428D0_4
{
    S_002428D0_4_0* unk0; // 0
};

// 0x18 bytes, as far as is known
class EnemyStatePressDownParam
{
public:
    EnemyStatePressDownParam(); // 00279AE0

    f32 unk0; // 0
    f32 mVelocityScale; // 4
    f32 mGravityAccel; // 8
    s32 mGroundStep; // C
    s32 mDownStep; // 10
    f32 mPlayerOffsetY; // 14
};

// 0x8 bytes, as far as is known
class al::NerveActionCtrl
{
public:
    NerveActionCtrl(alNerveFunction::NerveActionCollector* collector); // 001CD38C
    al::Nerve* findNerve(const char* actionName); // 00332A74

    s32 mActionNum; // 0
    al::NerveAction** mActions; // 4
};

// 0x4 bytes, as far as is known
struct S_002429DC_10
{
    S_002429DC_10* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002429DC_4
{
    S_002429DC_4* unk0; // 0
};

// 0x4c bytes, as far as is known
struct S_001C32D4_18_0
{
    u8 unk0[0x38];
    f32 unk38; // 38
    u8 unk3C[0xc];
    f32 unk48; // 48
};

// 0xc bytes, as far as is known
class alNerveFunction::NerveActionCollector
{
public:
    NerveActionCollector(); // 00211C20

    s32 mActionNum; // 0
    al::NerveAction* mFirstAction; // 4
    al::NerveAction* mLastAction; // 8
};

// 0xc bytes, as far as is known
struct S_0027C138
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace rp { void initItem(al::LiveActor* actor, const al::ActorInitInfo& info, ItemType itemType); } // 0011BA78
namespace rp { void initItemSuperStar(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0011BFD4
namespace rp { void initItemPoison(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0011C3EC
namespace rp { void initItemCountUpTimer(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0011C974
namespace rp { void startCounterCoinFlash(al::IUseNerve* counterCoin); } // 0012B910
namespace rp { bool isSensorPassThroughRing(al::LiveActor* actor, al::HitSensor* sensor); } // 00136468
namespace rp { bool tryInitRingShadowByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Matrix34f* mtx, s32 argIndex); } // 00136540
namespace rp { bool tryInitShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans, s32 argIndex); } // 0013661C
namespace rp { bool tryInitShadowLengthRateByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans, s32 argIndex); } // 001366A8
namespace rp { void getCoin(al::LiveActor* actor); } // 001367A8
namespace rp { void startCounterPlayerLeftFlash(); } // 00136810
namespace al { void setShadowSizeRateAll(al::LiveActor* actor, const sead::Vector3f& rate); } // 001C1EE0
namespace al { void startMatAnim(al::LiveActor* actor, const char* animName, s32 index); } // 001C32C4
namespace al { bool isMatAnimPlaying(al::LiveActor* actor, const char* animName); } // 001D2BF0
namespace al { bool isMtpAnimOneTime(al::LiveActor* actor, const char* animName); } // 001D2C60
namespace al { bool isMtsAnimOneTime(al::LiveActor* actor, const char* animName); } // 001D2C70
namespace al { bool isVisAnimPlaying(al::LiveActor* actor, const char* animName); } // 001D2CE0
namespace al { bool killIfInDeathArea(al::LiveActor* actor); } // 001DB64C
namespace al { void invalidateFarClipping(al::LiveActor* actor); } // 001DBCE0
namespace al { void invalidateHitSensor(al::LiveActor* actor, const char* name); } // 001EB944
namespace al { void setHitSensorPosPtr(al::LiveActor* actor, const char* name, sead::Vector3f* pos); } // 001EB9C8
namespace al { al::SubActorKeeper* initSubActorKeeperNoFile(al::LiveActor* actor, const al::ActorInitInfo& info, s32 maxNum); } // 001EBE60
namespace al { f32 getScaleY(al::LiveActor* actor); } // 001EC52C
namespace al { al::BreakModel* createBreakModel(al::LiveActor* parent, const al::ActorInitInfo& info, sead::Matrix34f* parentMtx, const char* actionName); } // 00218948
namespace al { f32 calcRailCoordToEdge(al::LiveActor* actor); } // 00223EE4
namespace rp { void moveTransLocalUp70(al::LiveActor* actor); } // 00224A74
namespace rp { void initItemBoomerangFlower(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00225CE0
namespace rp { void initItemKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00226C90
namespace rp { void appearCountUpCoinThreeThunk(al::LiveActor* actor, const sead::Vector3f& trans); } // 00227004
namespace rp { void appearCountUpCoinThree(al::LiveActor* actor, const sead::Vector3f& trans); } // 00227008
namespace rp { void appearCoinByMsg(al::LiveActor* actor, u32 msg); } // 002271BC
namespace rp { void appearCoinByMsg(al::LiveActor* actor, const sead::Vector3f& trans, u32 msg); } // 002271E0
namespace rp { void initItemFireFlower(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00227354
namespace al { al::CameraTicket* initObjectCameraNoPlacementId(al::LiveActor* actor, const char* cameraName); } // 002278C4
namespace al { al::CameraTicket* initObjectCamera(al::LiveActor* actor, s32 placementCameraId, const char* cameraName); } // 002278D0
namespace rp { void initItemSuperLeaf(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00227980
namespace al { const char* getModelName(al::LiveActor* actor); } // 00227CDC
namespace rp { void appearPopCoins(al::LiveActor* actor, const sead::Vector3f& pos, const sead::Vector3f& gravity, const sead::Vector3f& trans, f32 speedUp, s32 num, sead::Quatf* quat); } // 00227CE8
namespace rp { void boundFireBall(al::HitSensor* sensor, const sead::Vector3f& position, const sead::Vector3f& normal); } // 00227E94
namespace rp { void boundFireBall(al::LiveActor* fireBall, const sead::Vector3f& position, const sead::Vector3f& normal); } // 00227EB4
namespace al { void initJointLocalYRotator(al::LiveActor* actor, f32* degree, const char* jointName); } // 0023FDB4
namespace al { void initJointLocalAxisRotator(al::LiveActor* actor, f32* degree, s32 jointIndex, s32 axis); } // 0023FDE4
namespace al { bool turnQuatToDirection(al::LiveActor* actor, const sead::Vector3f& dir, f32 degree); } // 00240E00
namespace al { void rotateQuatLocalAxisDegree(sead::Quatf* outQuat, const sead::Quatf& quat, s32 axis, f32 degree); } // 00241708
namespace al { void setRailPosToNearestPos(al::LiveActor* actor, const sead::Vector3f& pos); } // 00242A30
namespace al { f32 getClippingRadius(al::LiveActor* actor); } // 00244CFC
namespace al { bool getByamlKeyBool(const al::ByamlIter& iter, const char* key); } // 0024BB74
namespace al { const char* getByamlKeyStringOrNULL(const al::ByamlIter& iter, const char* key); } // 0024BB98
namespace al { const char* getByamlKeyString(const al::ByamlIter& iter, const char* key); } // 0024BBBC
namespace al { void startSklAnimForAction(al::LiveActor* actor, const char* animName, const char* actionName, s32 index); } // 0024E73C
namespace al { void startMtsAnim(al::LiveActor* actor, const char* animName); } // 0024E990
namespace al { al::HitSensor* getHitSensor(al::LiveActor* actor, const char* name); } // 0024EDE4
namespace al { bool tryStartVisAnimIfExist(al::LiveActor* actor, const char* animName); } // 0024FC60
namespace al { bool tryStartMtsAnimIfExist(al::LiveActor* actor, const char* animName); } // 0024FCB0
namespace al { bool tryStartMatAnimIfExist(al::LiveActor* actor, const char* animName, s32 index); } // 0024FD00
namespace al { bool tryStartSklAnimIfExist(al::LiveActor* actor, const char* animName, s32 index); } // 0024FD44
namespace al { sead::Matrix34f* getJointMtxPtr(al::LiveActor* actor, const char* jointName); } // 002519A0
namespace al { void startHitReaction(al::LiveActor* actor, const char* reactionName, al::HitSensor* sensor, al::HitSensor* otherSensor); } // 00252AAC
namespace al { al::PartsModel* createPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* name, const char* archiveName, sead::Matrix34f* parentMtx); } // 00253764
namespace al { void setShadowLengthAll(al::LiveActor* actor, f32 length); } // 00253FDC
namespace alSensorFunction { void updateHitSensorsAll(al::LiveActor* actor); } // 0025872C
namespace al { al::HitSensor* addHitSensorEnemy(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius); } // 00260A04
namespace al { void calcRailPosAtCoord(sead::Vector3f* pos, al::LiveActor* actor, f32 coord); } // 00260F34
namespace al { f32 getRailTotalLength(al::LiveActor* actor); } // 00260F94
namespace al { const char* getPlayingSklAnimName(al::LiveActor* actor, s32 index); } // 00262578
namespace al { bool tryStartMtpAnimIfExist(al::LiveActor* actor, const char* animName); } // 00265120
namespace rp { ItemType initItemByObjectName(al::LiveActor* actor, const al::ActorInitInfo& info, const char* prefix); } // 0026619C
namespace al { bool isClosedRail(al::LiveActor* actor); } // 0026723C
namespace al { bool tryGetTrans(sead::Vector3f* trans, const al::ActorInitInfo& info); } // 0026724C
namespace rp { bool isMsgRollingAttack15(u32 msg); } // 002672F8
namespace al { void startHitReactionDisappear(al::LiveActor* actor); } // 0026734C
namespace al { void startLevelSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName); } // 0026735C
namespace al { void startHitReactionHit(al::LiveActor* actor); } // 0026738C
namespace al { void initJointLocalZRotator(al::LiveActor* actor, f32* degree, const char* jointName); } // 00267E10
namespace rp { void appearPopCoinsRandom(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, s32 num, f32 range, bool isCountUp); } // 00268040
namespace al { void initActorSeKeeper(al::LiveActor* actor, const sead::SafeString& userName, s32 maxSeNum); } // 0026813C
namespace rp { void createChildSteps(const al::ActorInitInfo& info, al::LiveActor* parent); } // 00268178
namespace al { void rotateVectorDegree(sead::Vector3f* vec, const sead::Vector3f& axis, f32 degree); } // 00268230
namespace rp { void appearCountUpCoin(al::LiveActor* actor, const sead::Vector3f& trans); } // 00269378
namespace al { bool tryGetArg4(s32* arg, const al::ActorInitInfo& info); } // 002693D0
namespace al { void setQuatRotatedLocalAxisDegree(al::LiveActor* actor, const sead::Quatf& quat, s32 axis, f32 degree); } // 0026942C
namespace al { f32 calcNerveSmoothRate(al::IUseNerve* user, s32 stepNum); } // 0026945C
namespace al { f32 calcSmoothRate(f32 rate); } // 0026946C
namespace al { f32 getRailCoord(al::LiveActor* actor); } // 0026948C
namespace al { al::CameraTicket* initObjectCamera(al::LiveActor* actor, const al::ActorInitInfo& info, const char* cameraName); } // 00269A24
namespace rp { void appearItemSuperLeaf(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0026BEBC
namespace rp { void appearItemKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0026BF38
namespace al { void expandClippingRadiusByShadowLength(al::LiveActor* actor, sead::Vector3f* clippingTrans, f32 shadowLength); } // 0026C58C
namespace al { bool tryGetArg(s32* arg, const al::ActorInitInfo& info, s32 index); } // 0026C680
namespace rp { f32 getCoinRotateY(); } // 0026C704
namespace rp { void setQuatCoinRotateY(al::LiveActor* actor, const sead::Quatf& quat, f32 offsetDegree); } // 0026C720
namespace al { void setQuatRotatedYDirDegree(al::LiveActor* actor, const sead::Quatf& quat, f32 degree); } // 0026C750
namespace al { void* getActorParam(al::LiveActor* actor, const char* paramName); } // 0026C97C
namespace al { al::JointLookAtController* initJointLookAtController(al::LiveActor* actor, s32 num); } // 0026CA4C
namespace al { al::SwitchOnAreaGroup* createSwitchOnAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0026D494
namespace al { al::SwitchKeepOnAreaGroup* createSwitchKeepOnAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0026D514
namespace al { void initJointLocalXRotator(al::LiveActor* actor, f32* degree, const char* jointName); } // 0026D5D8
namespace al { void initHitSensor(al::LiveActor* actor, s32 num); } // 0026E644
namespace al { sead::Vector3f* getRotatePtr(al::LiveActor* actor); } // 0026E73C
namespace al { void rotateQuatYDirRandomDegree(al::LiveActor* actor); } // 0026EF60
namespace rp { void appearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, bool isCountUp); } // 0026FB68
namespace al { f32 getSensorRadius(al::LiveActor* actor); } // 002700D8
namespace al { void makeMtxUpSidePos(sead::Matrix34f* mtx, const sead::Vector3f& up, const sead::Vector3f& side, const sead::Vector3f& pos); } // 00270124
namespace rp { void initItemAppearByStageSwitch(al::LiveActor* actor, const al::ActorInitInfo& info, const al::FunctorBase& onAppear, const al::FunctorBase& onAppearByArg); } // 00270150
namespace al { bool tryStartActionIfExist(al::LiveActor* actor, const char* actionName); } // 00270634
void makeRotation(sead::Matrix34f* out, sead::Quatf* quat); // 00270770
void makeQuat(sead::Quatf* out, sead::Vector3f* axis, f32 angle); // 0027083C
namespace al { bool tryGetArg1(f32* arg, const al::ActorInitInfo& info); } // 00270894
namespace rp { s32 getPlayerFigure(); } // 002708BC
namespace rp { DemoSceneObjHolder* createDemoSceneObjHolder(const char* stageName, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder); } // 002708D4
namespace al { bool listenStageSwitchOnAppear(al::IUseStageSwitch* user, const al::FunctorBase& onAppear); } // 002709F4
namespace al { void moveTransLocalAxis(al::LiveActor* actor, s32 axis, f32 distance); } // 00270FBC
namespace al { void updatePoseQuat(al::LiveActor* actor, const sead::Quatf& quat); } // 00271020
namespace al { al::AudioKeeper* createAudioKeeper(const sead::SafeString& userName, s32 maxSeNum); } // 00271030
namespace al { al::Se* startSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName); } // 00271094
namespace rp { void addCoin(); } // 00271108
namespace rp { bool killByDeathAreaOrFloorCode(al::LiveActor* actor); } // 0027128C
namespace al { void rotateVectorDegreeY(sead::Vector3f* vec, f32 degree); } // 002712F8
namespace al { void startMclAnim(al::LiveActor* actor, const char* animName); } // 00271328
namespace al { void setMclAnimFrameRate(al::LiveActor* actor, f32 frameRate); } // 00271338
namespace al { void setMclAnimFrame(al::LiveActor* actor, f32 frame); } // 00271348
namespace al { void calcDirBetweenSensorsH(sead::Vector3f* dir, al::HitSensor* from, al::HitSensor* to); } // 00271358
namespace al { bool isRailReachedEdge(al::LiveActor* actor); } // 00271388
namespace al { bool moveSyncRail(al::LiveActor* actor, f32 speed); } // 00271394
namespace al { void validateShadow(al::LiveActor* actor, const char* shadowName); } // 002728B8
namespace al { void invalidateShadow(al::LiveActor* actor, const char* shadowName); } // 00272910
namespace al { void getRandomVector(sead::Vector3f* vec, f32 range); } // 00272A04
namespace rp { bool trySetShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, sead::Vector3f* clippingTrans, bool isKeepShown); } // 0027314C
namespace rp { bool trySetShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, bool isKeepShown); } // 0027323C
namespace al { void setShadowSize(al::LiveActor* actor, const sead::Vector3f& size, s32 index); } // 00273BCC
namespace al { bool expandClippingRadiusToGround(al::LiveActor* actor, sead::Vector3f* clippingTrans, f32 checkLength); } // 00273C44
namespace al { sead::Vector3f* getShadowSize(al::LiveActor* actor, s32 index); } // 00273DD8
namespace al { al::SubActorKeeper* initSubActorKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum); } // 002742D8
namespace al { bool tryGetArg3(f32* arg, const al::ActorInitInfo& info); } // 002742FC
namespace al { void setQuat(al::LiveActor* actor, const sead::Quatf& quat); } // 00274310
namespace al { void setQuatRotatedXDirDegree(al::LiveActor* actor, const sead::Quatf& quat, f32 degree); } // 00274344
namespace al { void setShadowSize(al::LiveActor* actor, const char* shadowName, const sead::Vector3f& size); } // 00277A74
namespace al { sead::Vector3f* getShadowSize(al::LiveActor* actor, const char* shadowName); } // 00277A9C
namespace al { bool tryGetArg8(f32* arg, const al::ActorInitInfo& info); } // 00277AB0
namespace al { void setShadowBaseMtx(al::LiveActor* actor, sead::Matrix34f* mtx, const char* shadowName); } // 00277AC4
namespace al { void invalidateHitSensors(al::LiveActor* actor); } // 00277AE8
namespace al { void setSensorFollowPosOffset(al::LiveActor* actor, const char* name, const sead::Vector3f& offset); } // 00277AFC
namespace al { sead::Vector3f& getSensorFollowPosOffset(al::LiveActor* actor, const char* name); } // 00277B1C
namespace al { void setSensorRadius(al::LiveActor* actor, const char* name, f32 radius); } // 00277B30
namespace al { bool isMsgKickKouraAttack(u32 msg); } // 00277D6C
namespace al { s32 getRailPointNum(al::LiveActor* actor); } // 00277D7C
namespace al { void initExecutorMapObjMovement(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00277DD8
namespace al { void startMclAnimAndSetFrameAndStop(al::LiveActor* actor, const char* animName, f32 frame); } // 00277E00
namespace rp { void initItemOneUp(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num); } // 00277E54
namespace rp { ItemType findItemType(const char* typeName); } // 00277EBC
namespace al { void rotateQuatYDirDegree(sead::Quatf* outQuat, const sead::Quatf& quat, f32 degree); } // 002783B4
namespace al { f32 getScaleX(al::LiveActor* actor); } // 00278438
namespace al { void startHitReactionBlowHit(al::LiveActor* actor); } // 00278464
namespace al { bool isCollided(al::LiveActor* actor); } // 00278470
namespace rp { void startHitReactionBlowHitByMsg(u32 msg, al::LiveActor* actor); } // 002784B4
namespace al { bool isExistJoint(al::LiveActor* actor, const char* jointName); } // 002785D4
namespace al { bool isSensorNpc(al::HitSensor* sensor); } // 002785F0
namespace al { void connectPoseQT(al::LiveActor* actor, al::MtxConnector* connector); } // 002791F0
namespace al { void initJointLocalTransController(al::LiveActor* actor, sead::Vector3f* trans, const char* jointName); } // 002793B4
namespace al { void addVelocity(al::LiveActor* actor, const sead::Vector3f& velocity); } // 00279AB8
namespace al { bool isValidStageSwitchA(al::IUseStageSwitch* user); } // 00279B5C
namespace al { bool tryGetObjectName(const char**name, const al::ActorInitInfo& info); } // 00279BAC
namespace al { void startHitReactionDeath(al::LiveActor* actor); } // 00279E34
namespace al { bool isOnGround(al::LiveActor* actor, u32 interval); } // 00279ECC
namespace al { bool getFirstPolyOnArrow(sead::Vector3f* hitPosition, al::Triangle* triangle, const sead::Vector3f& start, const sead::Vector3f& dir, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter); } // 0027A02C
namespace al { void onDrawClipping(al::LiveActor* actor); } // 0027A154
namespace al { bool isSensorEnemyAttack(al::HitSensor* sensor); } // 0027A4D0
namespace al { bool sendMsg53(al::HitSensor* receiver, al::HitSensor* sender); } // 0027A4E4
namespace al { bool isSensorEnemy(al::HitSensor* sensor); } // 0027A500
namespace rp { bool receiveMsgTrampleAndSetNerve(u32 msg, al::HitSensor* other, al::HitSensor* self, al::LiveActor* actor, al::Nerve* nerve); } // 0027A530
namespace al { void startHitReaction(al::LiveActor* actor, const char* reactionName); } // 0027A588
namespace al { sead::Vector3f& getActorTrans(al::HitSensor* sensor); } // 0027A5B8
namespace rp { sead::Vector3f& getPlayerTrans(); } // 0027A5C0
namespace rp { sead::Vector3f& getPlayerPos(); } // 0027A5C4
namespace al { void calcFrontDirByQuat(sead::Vector3f* frontDir, al::LiveActor* actor); } // 0027A5D4
namespace al { bool isLessEqualStep(al::IUseNerve* user, s32 step); } // 0027A5F4
namespace al { void startHitReactionBlowHitDirect(al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor); } // 0027A61C
namespace rp { s32 appearCoinLimited(KillerGenerator* coinHost, al::LiveActor* actor, s32 coinNum); } // 0027A654
namespace al { bool isMsgPlayerBoomerangAttack(u32 msg); } // 0027A6BC
namespace al { void initActorNoPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0027AC70
namespace rp { void initItemPopCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num); } // 0027B514
namespace al { void setSyncRailToStart(al::LiveActor* actor); } // 0027B604
namespace al { void faceToDirection(al::LiveActor* actor, const sead::Vector3f& dir); } // 0027C0C0
namespace al { sead::Vector3f& getRailDir(al::LiveActor* actor); } // 0027C138
namespace al { void setCollisionSyncMtx(al::LiveActor* actor, sead::Matrix34f* mtx); } // 0027C158
namespace nn { namespace math { void MTX33Copy(nn::math::MTX33* out, nn::math::MTX33* mtx); } } // 0027C164
namespace nn { namespace math { void MTX34ToMTX33(nn::math::MTX33* out, sead::Matrix34f* mtx); } } // 0027C170
void copyMatrix(sead::Matrix34f* out, sead::Matrix34f* in); // 0027C184
namespace al { s32 getRailSectionIndex(al::LiveActor* actor); } // 0027D084
namespace al { void calcUpDir(sead::Vector3f* upDir, al::LiveActor* actor); } // 0027D098
namespace al { void calcSideDir(sead::Vector3f* sideDir, al::LiveActor* actor); } // 0027D0D8
namespace al { al::LiveActor* getSubActor(al::LiveActor* actor, const char* name); } // 0027D118
namespace rp { void appearCountUpCoinThreeAbove(al::LiveActor* actor, const sead::Vector3f& trans); } // 0027D368
namespace al { void makeQuatFrontUp(sead::Quatf* quat, const sead::Vector3f& front, const sead::Vector3f& up); } // 0027D4D0
namespace al { sead::Vector3f& getFront(al::LiveActor* actor); } // 0027D518
namespace al { sead::Vector3f& getRailPos(al::LiveActor* actor); } // 0027D528
namespace al { bool sendMsgEnemyAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 0027D564
namespace al { sead::Vector3f& getGravity(al::LiveActor* actor); } // 0027D580
namespace al { bool normalizeOrZero(sead::Vector3f* vec); } // 0027D5BC
namespace al { bool isLessStep(al::IUseNerve* user, s32 step); } // 0027D614
namespace al { bool sendMsg42(al::HitSensor* receiver, al::HitSensor* sender); } // 0027D63C
namespace al { void startHitReactionPressDown(al::LiveActor* actor); } // 0027D658
namespace rp { bool isMsgTrample7Or10(u32 msg); } // 0027D66C
namespace rp { void startHitReactionBlowHitByMsg(u32 msg, al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor); } // 0027D680
namespace rp { void startHitReactionAttackerByMsg(u32 msg, al::HitSensor* self, al::HitSensor* attacker); } // 0027D758
namespace al { sead::Vector3f& getScale(al::LiveActor* actor); } // 0027E9D4
namespace al { void setScaleAll(al::LiveActor* actor, f32 scale); } // 0027E9E4
namespace al { void startHitReactionBreak(al::LiveActor* actor); } // 0027EC8C
namespace al { bool trySyncStageSwitchAppearOnly(al::LiveActor* actor); } // 0027EC9C
namespace al { void registerSubActorSyncClipping(al::LiveActor* actor, al::LiveActor* subActor); } // 0027ED18
namespace al { sead::Quatf& getQuat(al::LiveActor* actor); } // 0027EE1C
namespace rp { void initItemCountUpCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num); } // 0027EE2C
namespace rp { void initShadowByArg4AndArg5(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans); } // 0027EFA8
namespace rp { bool isPlayerFigureMini(); } // 0027F2B8
namespace rp { bool tryBreakSnow(al::LiveActor* actor); } // 0027F2CC
namespace al { bool isMsgUpperPunch(u32 msg); } // 0027F328
namespace al { void setTrans(al::LiveActor* actor, const sead::Vector3f& trans); } // 0027F38C
namespace al { sead::Quatf* getQuatPtr(al::LiveActor* actor); } // 0027F3AC
namespace al { sead::Vector3f* getTransPtr(al::LiveActor* actor); } // 0027F3BC
namespace al { f32 calcNerveRate(al::IUseNerve* user, s32 stepNum); } // 0027F3C8
namespace al { void initNerveAction(al::LiveActor* actor, const char* actionName, alNerveFunction::NerveActionCollector* collector, s32 maxStateNum); } // 0027FB3C
namespace rp { void updateItemScaleState(al::LiveActor* actor, al::NerveStateBase* scaleState); } // 0027FF38
namespace al { void startHitReactionGet(al::LiveActor* actor); } // 00280268
namespace al { sead::Vector3f& getTrans(al::LiveActor* actor); } // 00280284
namespace rp { bool receiveMsgItemCommon(u32 msg, al::HitSensor* other, al::HitSensor* self, al::LiveActor* actor, al::NerveStateBase* scaleState); } // 00280290
namespace rp { bool isPlayerChangingFigure(al::HitSensor* playerSensor); } // 002803EC
namespace rp { bool isMsgItemGetOneUp(u32 msg); } // 0028040C
namespace rp { bool isMsgItemGet(u32 msg); } // 00280410
namespace al { bool initStageSwitchAppear(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 00280530
namespace al { void initMapPartsActor(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00280584
namespace al { bool isMtsAnimPlaying(al::LiveActor* actor, const char* animName); } // 002922D8
namespace al { bool isEqualString(const char* a, const char* b); } // 00292300
namespace rp { void flashCounterCoin(); } // 002CCE48
namespace rp { void flashCounterPlayerLeft(); } // 002CD5D4
namespace rp { bool tryInitMysteryBoxKind(al::LiveActor* actor, const al::ActorInitInfo& info); } // 002CEFD8
namespace rp { bool addItemStockKinokoSuper(const sead::Vector3f& position); } // 002CF398
namespace rp { void initItemSuperLeafAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info); } // 002D0510
namespace al { void initMapPartsActorByPlacementName(al::LiveActor* actor, const al::ActorInitInfo& info); } // 002D5660
namespace al { s32 calcSegmentPlaneHit(al::Segment* segment, al::Plane* plane, f32* hitRate); } // 002F26D8

extern s32 data_003A9820;
extern u8 data_003D9D0C[];
extern u8 data_003DA288[];
extern KinokoPoisonNrvPopUpFront sKinokoPoisonNrvPopUpFront;
extern CounterMarioNrvFlash sCounterMarioNrvFlash;
extern SnowCoverNrvBreak sSnowCoverNrvBreak;
extern sead::Vector3f sCountUpCoinAppearOffset;
extern sead::Vector3f sCountUpCoinThreeOffsets[3];
extern sead::Vector3f sDefaultGroundNormal;
