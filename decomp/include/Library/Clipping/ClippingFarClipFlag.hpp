#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ClippingActorHolder; }
namespace al { class ClippingActorInfo; }
namespace al { class ClippingActorInfoList; }
namespace al { class ClippingJudge; }
namespace al { class LiveActor; }

// 0x18 bytes, as far as is known
class al::ClippingActorHolder
{
public:
    ClippingActorHolder(s32 maxActorNum); // 001DC104
    void setClippingInfo(al::LiveActor* actor, sead::Vector3f* transPtr, f32 radius); // 001D40C0
    al::ClippingActorInfo* registerActor(al::LiveActor* actor); // 001DBC8C
    al::ClippingActorInfo* initGroupClipping(al::LiveActor* actor, s32 groupId); // 001DBD64
    void invalidateClipping(al::LiveActor* actor); // 001DBE44
    void addToClippingTarget(al::LiveActor* actor); // 001DBF14
    f32 getClippingRadius(al::LiveActor* actor); // 00244D1C
    al::ClippingActorInfo* findInfo(al::LiveActor* actor); // 00335130
    void update(al::ClippingJudge* judge); // 001DC0C8
    void setFarClipFlag(al::LiveActor* actor, u16 farClipFlag); // 001DBD04
    void validateClipping(al::LiveActor* actor); // 00243D84

    s32 mMaxActorNum; // 0
    s32 mActorNum; // 4
    al::ClippingActorInfoList* mTargetList; // 8
    al::ClippingActorInfoList* mInvalidList; // C
    al::ClippingActorInfoList* mDeadList; // 10
    al::ClippingActorInfoList* mGroupTargetList; // 14
};
