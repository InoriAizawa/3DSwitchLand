#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_002691E8_0;
class WalkerStateParam;
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }
namespace al { class LayoutAppearWait; }
namespace al { class LayoutAppearWaitNrvAppear; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_002691E8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
class WalkerStateParam
{
public:
    WalkerStateParam(); // 00211D54

    f32 mGravity; // 0
    f32 mAirFriction; // 4
    f32 mGroundFriction; // 8
    f32 mFindDistance; // C
    f32 mSightDistance; // 10
    f32 mSightDegreeH; // 14
    f32 mSightDegreeV; // 18
    f32 mFallCheckDistance; // 1C
};

namespace al { al::LayoutAppearWait* createLayoutAppearWait(const char* name, const char* archiveName, const al::LayoutInitInfo& info); } // 002691E8
namespace rp { bool isPlayerInWalkerSight(al::LiveActor* actor, const sead::Vector3f& front, WalkerStateParam* param); } // 00269258
namespace al { bool isInSightFan(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 distance, f32 degreeH, f32 degreeV); } // 00269288
namespace al { sead::Vector3f& getNextKeyTrans(al::KeyPoseKeeper* keyPoseKeeper); } // 00269354
namespace al { bool isSensorCollisionParts(al::HitSensor* sensor); } // 00269364

extern al::LayoutAppearWaitNrvAppear sLayoutAppearWaitNrvAppear;
