#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x6c bytes
class PropellerBlockPropeller : public al::LiveActor
{
public:
    PropellerBlockPropeller(al::LiveActor* host, const char* jointName, al::ActorInitInfo* info, const char* name); // 001A8484
    virtual void control(); // 001A8388 v4C

    al::LiveActor* mHost; // 60
    sead::Matrix34f* mJointMtx; // 64
    bool mIsFollowJointUp; // 68
    u8 unk69[0x3];
};
