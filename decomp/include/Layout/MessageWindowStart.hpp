#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseSelectPlayerNrvRunToWorld;
class CourseSelectPlayerNrvRunToWorldEnd;
struct S_00257D50;
struct S_00257D88;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00257D50
{
    sead::SafeString* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00257D88
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

namespace sead { bool isMatchPattern(const char* text, const char**pattern); } // 00257994
namespace al { void startSeVolume(const char* presetName, s32 frames); } // 00257A34
namespace rp { bool isMessageWindowAlive(); } // 00257A60
namespace rp { void startMessageWindow(const char* fileName, const char* label, bool isWait); } // 00257A84
namespace al { bool turnQuatVecToVec(sead::Quatf* out, const sead::Quatf& quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 radian); } // 00257B00
namespace rp { void updateItemMoveVelocity(al::LiveActor* actor, f32 accel, f32 gravity, f32 groundFriction, f32 airFrictionH, f32 airFrictionV); } // 00257C28
namespace al { void scaleVelocityHV(al::LiveActor* actor, f32 scaleH, f32 scaleV); } // 00257D08
namespace rp { s32 getCameraIdArg(const al::ActorInitInfo& info); } // 00257D50

extern CourseSelectPlayerNrvRunToWorld sCourseSelectPlayerNrvRunToWorld;
extern CourseSelectPlayerNrvRunToWorldEnd sCourseSelectPlayerNrvRunToWorldEnd;
