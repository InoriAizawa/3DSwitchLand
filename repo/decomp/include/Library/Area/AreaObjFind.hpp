#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0024C970;
namespace al { class LiveActor; }

// 0x48 bytes, as far as is known
struct S_0024C970
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

namespace al { bool isPadTriggerStart(s32 port); } // 0024CA3C
namespace al { bool isPadTrigger(s32 port, s32 mask); } // 0024CA44
namespace al { bool isNearAngleDegree(const sead::Vector3f& a, const sead::Vector3f& b, f32 degree); } // 0024CA9C
namespace al { bool isVisAnimExist(al::LiveActor* actor, const char* animName); } // 0024CB94
namespace al { bool isMatAnimExist(al::LiveActor* actor, const char* animName); } // 0024CBB0
namespace al { bool isMtsAnimExist(al::LiveActor* actor, const char* animName); } // 0024CBCC
namespace al { bool isMtpAnimExist(al::LiveActor* actor, const char* animName); } // 0024CBE8
namespace al { bool isMclAnimExist(al::LiveActor* actor, const char* animName); } // 0024CC04
namespace al { bool isSklAnimExist(al::LiveActor* actor, const char* animName); } // 0024CC20
