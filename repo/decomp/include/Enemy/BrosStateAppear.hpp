#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class BrosStateAppear;
class BrosStateAppearNrvJump;
class BrosStateAppearParam;
struct S_00157CF8;
struct S_00157CF8_0;
struct S_C_003C9CE4_10;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_00157CF8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00157CF8
{
    S_00157CF8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C9CE4_10
{
    s32 unk0; // 0
};

// 0x30 bytes
class BrosStateAppear : public al::NerveStateBase
{
public:
    BrosStateAppear(al::LiveActor* actor, const al::ActorInitInfo& info, al::LiveActor* weapon, sead::Vector3f* connectedTrans, bool isConnected); // 00157CF8
    virtual void appear(); // 00280628 v10
    virtual void kill(); // 00157CC4 v14

    al::LiveActor* mActor; // C
    BrosStateAppearParam* mParam; // 10
    al::LiveActor* mWeapon; // 14
    sead::Vector3f* mConnectedTrans; // 18
    sead::Vector3f mInitTrans; // 1C
    f32 unk28; // 28
    bool mIsConnected; // 2C
    bool mIsInvalidClipping; // 2D
    u8 unk2E[0x2];
};

extern BrosStateAppearNrvJump sBrosStateAppearNrvJump;
