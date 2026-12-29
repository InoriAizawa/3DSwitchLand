#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001C96B8_134;
struct S_001C9C84;
struct S_001D0750_0_4;
struct S_001EB784;
struct S_001EB784_0;
namespace al { class ActorInitInfo; }
namespace al { class CollisionObj; }
namespace al { class HitSensor; }
namespace al { class KCPrismData; }
namespace al { class KCPrismHeader; }
namespace al { class Resource; }

// 0x4 bytes, as far as is known
struct S_001C96B8_134
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
class al::KCPrismHeader
{
public:
    sead::Vector3f* mPositions; // 0
    sead::Vector3f* mNormals; // 4
    al::KCPrismData* mPrisms; // 8
    u8* mBlocks; // C
    f32 mThickness; // 10
    sead::Vector3f mAreaMin; // 14
    u32 mAreaMaskX; // 20
    u32 mAreaMaskY; // 24
    u32 mAreaMaskZ; // 28
    s32 mBlockShift; // 2C
    s32 mAreaShiftY; // 30
    s32 mAreaShiftZ; // 34
};

// 0xc bytes, as far as is known
struct S_001D0750_0_4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001C9C84
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001EB784
{
    S_001EB784_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001EB784_0
{
    S_001EB784_0* unk0; // 0
};

// Collision without a model, for a second piece of collision of an actor.
// 0x60 bytes
class al::CollisionObj : public al::LiveActor
{
public:
    CollisionObj(al::LiveActor* parent, const al::ActorInitInfo& info, const char* collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx); // 001BF8C8
    CollisionObj(al::LiveActor* parent, const al::ActorInitInfo& info, const char* collisionName, sead::Matrix34f* syncMtx); // 0026FCB0
    CollisionObj(const al::ActorInitInfo& info, const char* archiveName, const char* collisionName, sead::Matrix34f* syncMtx); // 0027932C

};

namespace al { void initActorCollisionWithArchiveName(al::LiveActor* actor, const sead::SafeString& archiveName, const sead::SafeString& collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx); } // 001E85F8
namespace al { void registerExecutorCollisionObj(al::LiveActor* actor, const al::ActorInitInfo& info); } // 0024F894
namespace al { void initActorCollisionWithResource(al::LiveActor* actor, al::Resource* resource, const sead::SafeString& collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx, const char* suffix); } // 0024F8C4
