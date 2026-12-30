#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ClippingActorInfo; }
namespace al { class ClippingJudge; }
namespace al { class LightParam; }
namespace al { class LiveActor; }

// 0x20 bytes, as far as is known
class al::ClippingActorInfo
{
public:
    ClippingActorInfo(al::LiveActor* actor); // 001D415C
    void setTypeSphere(sead::Vector3f* transPtr, f32 radius); // 001D4134
    void updateClipping(al::ClippingJudge* judge); // 001D402C
    bool judgeClipping(al::ClippingJudge* judge); // 003313BC
    bool isGroupClipping(); // 0033427C

    al::LiveActor* mActor; // 0
    sead::Vector3f* mTransPtr; // 4
    f32 mRadius; // 8
    f32 mNearClipDistance; // C
    s32 mGroupId; // 10
    u16 mFarClipFlag; // 14
    u8 unk16[0x2];
    u8* mViewFlag; // 18
    s32 mViewId; // 1C
};

namespace al { u32 getStrikeSphereInfoNum(); } // 00334290
namespace al { void calcLightDirection(al::LightParam* light, sead::Vector3f* direction); } // 003342B0
