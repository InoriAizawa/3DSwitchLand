#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001C2A04_10_C;
struct S_001C2BC0;
struct S_001D402C_0;
struct S_001D402C_0_0;
struct S_001DC324_4;
struct S_00243BA0_8;
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class ClippingActorInfo; }
namespace al { class ClippingActorInfoList; }
namespace al { class ClippingGroup; }
namespace al { class ClippingGroupHolder; }
namespace al { class ClippingJudge; }
namespace al { class LiveActor; }
namespace al { class ViewGroup; }
namespace al { class ViewGroupHolder; }
namespace sead { class StereoCamera; }

// 0x4 bytes, as far as is known
struct S_001C2A04_10_C
{
    al::ViewGroup* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C2BC0
{
    s32 unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_001D402C_0_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_001DC324_4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00243BA0_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
class al::ViewGroupHolder
{
public:
    ViewGroupHolder(); // 001C2BE8
    void update(); // 001C2AD8
    void endInit(); // 001C2BC0

    al::AreaObjGroup* mViewCtrlAreaGroup; // 0
    al::ViewGroup* mDefaultGroup; // 4
    s32 mGroupNum; // 8
    al::ViewGroup** mGroups; // C
    u8 unk10; // 10
    u8 unk11[0x3];
};

// 0x8 bytes, as far as is known
class al::ViewGroup
{
public:
    s32 mViewId; // 0
    u8 mViewFlag; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
};

// 0x58 bytes, as far as is known
struct S_001D402C_0
{
    S_001D402C_0_0* unk0; // 0
    u8 unk4[0x51];
    s8 unk55; // 55
    u8 unk56[0x2];
};

// 0x10 bytes, as far as is known
class al::AreaObjGroup
{
public:
    AreaObjGroup(const char* name); // 001BF898
    void createBuffer(s32 maxAreaObjNum); // 001BF81C
    void registerAreaObj(al::AreaObj* areaObj); // 001BF874
    al::AreaObj* findAreaObj(const sead::Vector3f& position); // 0024C970
    void createCountedBuffer(); // 001BF840
    void addMaxAreaObjNum(); // 001BF864
    al::AreaObj* getAreaObj(s32 index); // 0026F3FC

    const char* mName; // 0
    al::AreaObj** mAreaObjs; // 4
    s32 mAreaObjNum; // 8
    s32 mMaxAreaObjNum; // C
};

// 0xc bytes, as far as is known
class al::ClippingActorInfoList
{
public:
    ClippingActorInfoList(s32 maxInfoNum); // 00243BA0
    bool isExist(al::LiveActor* actor); // 00243C24
    void add(al::ClippingActorInfo* actorInfo); // 00243DF8
    al::ClippingActorInfo* remove(al::LiveActor* actor); // 00243C64
    al::ClippingActorInfo* tryFind(al::LiveActor* actor); // 00243D44
    al::ClippingActorInfo* find(al::LiveActor* actor, s32* index); // 00243CEC

    s32 mMaxInfoNum; // 0
    s32 mInfoNum; // 4
    al::ClippingActorInfo** mInfos; // 8
};

// 0x8 bytes, as far as is known
class al::ClippingGroupHolder
{
public:
    ClippingGroupHolder(); // 001DC4DC
    void update(al::ClippingJudge* judge); // 001DC324
    void registerInfo(al::ClippingActorInfo* actorInfo, s32 groupId, s32 maxActorNum); // 001DC1DC

    s32 mGroupNum; // 0
    al::ClippingGroup** mGroups; // 4
};

namespace al { sead::StereoCamera* getSceneStereoCamera(); } // 001CD6A4
namespace rp { bool isPlayerInAreaObj(al::AreaObj* areaObj); } // 001D7AD8
namespace al { f32 getSceneCameraAspect(); } // 00276768
