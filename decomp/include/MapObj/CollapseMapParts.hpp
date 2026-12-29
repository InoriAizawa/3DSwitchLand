#pragma once

#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Action/ActionAnimDataInfoTypes.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CollapseMapParts;
class CollapseMapPartsNrvBreak;
struct S_001DB338_28;
struct S_001DB338_28_0;
struct S_00331788_10_0_8;
namespace al { class ActionAnimInfo; }
namespace al { class ActorInitInfo; }
namespace al { class AnimResource; }
namespace al { class AnimResourceTable; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace alNerveFunction { class NerveActionCollector; }

// 0x4 bytes, as far as is known
struct S_001DB338_28
{
    S_001DB338_28_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_001DB338_28_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0xc bytes, as far as is known
struct S_00331788_10_0_8
{
    const char* unk0; // 0
    u8 unk4[0x8];
};

// The animations that an action plays; mActionAnimType is the one whose frames count for the action.
// 0x4c bytes, as far as is known
class al::ActionAnimInfo
{
public:
    const char* mActionName; // 0
    s32 mSklAnimNum; // 4
    al::ActionAnimDataInfo* mSklAnims; // 8
    al::ActionAnimDataInfo mMatAnim; // C
    al::ActionAnimDataInfo mMclAnim; // 18
    al::ActionAnimDataInfo mMtpAnim; // 24
    al::ActionAnimDataInfo mMtsAnim; // 30
    al::ActionAnimDataInfo mVisAnim; // 3C
    ActionAnimType mActionAnimType; // 48
};

// The animations of one kind in a model's archive, by name.
// 0x8 bytes, as far as is known
class al::AnimResourceTable
{
public:
    AnimResourceTable(s32 maxResourceNum); // 0024E590
    void add(const char* name, void* resource); // 0024E560
    al::AnimResource* tryFind(const char* name); // 00216E34
    al::AnimResource* find(const char* name); // 0024E5D8

    s32 mResourceNum; // 0
    al::AnimResource* mResources; // 4
};

// Ground that falls some time after the player has stepped on it, and breaks.
// 0x8c bytes
class CollapseMapParts : public al::MapObjActor
{
public:
    CollapseMapParts(const sead::SafeString& a1); // 00169FC4
    virtual void init(const al::ActorInitInfo& info); // 00169B00 v04
    virtual void kill(); // 00169D4C v14
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016989C v34
    void exeBreak(); // 00169E1C
    void startBreak(); // 00169DBC
    void startFall(); // 00169D50

    sead::Vector3f mInitTrans; // 60
    s32 mFallTime; // 6C
    s32 mFallDelay; // 70
    s32 mFallSignTime; // 74
    S_002794DC unk78; // 78
    bool mIsExistFallSign; // 7C
    bool mIsExistBreak; // 7D
    bool mIsBreakable; // 7E
    bool mIsFallByTouch; // 7F
    sead::Vector3f mClippingCenter; // 80
};

namespace al { f32 getActionFrameMax(al::LiveActor* actor, const char* actionName); } // 00155A20
namespace al { f32 getAnimFrameMax(al::LiveActor* actor, const char* animName, ActionAnimType animType); } // 00155A44
namespace al { f32 getMtpAnimFrameMax(al::LiveActor* actor, const char* animName); } // 001DB338
namespace al { f32 getMtsAnimFrameMax(al::LiveActor* actor, const char* animName); } // 001DB348
namespace al { f32 getVisAnimFrameMax(al::LiveActor* actor, const char* animName); } // 001DB544
namespace al { f32 getMatAnimFrameMax(al::LiveActor* actor, const char* animName); } // 00262454
namespace al { f32 getMclAnimFrameMax(al::LiveActor* actor, const char* animName); } // 00262494
namespace al { f32 getSklAnimFrameMax(al::LiveActor* actor, const char* animName); } // 002624D4

extern u8 data_003D5C5C[];
extern CollapseMapPartsNrvBreak sCollapseMapPartsNrvBreak;
extern alNerveFunction::NerveActionCollector sCollapseMapPartsNerveActionCollector;
