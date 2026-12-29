#pragma once

#include "Types.hpp"

namespace al { class ClippingActorHolder; }
namespace al { class ClippingDirector; }
namespace al { class ClippingGroupHolder; }
namespace al { class ClippingJudge; }
namespace al { class LiveActor; }
namespace al { class ViewGroupHolder; }

// This is al::ClippingDirector: turns off actors that the camera can't see, and back on.
// 0x14 bytes
class al::ClippingDirector
{
public:
    ClippingDirector(s32 maxActorNum); // 001CEA3C
    virtual void execute(); // 001DC2F0 v00
    virtual void draw() {} // 00330448, v04
    void registerActor(al::LiveActor* actor, s32 viewId); // 001C2A04
    void initGroupClipping(al::LiveActor* actor, s32 groupId, s32 maxActorNum); // 001DC1A0
    void endInit(); // 001C2BB8

    al::ClippingJudge* mJudge; // 4
    al::ClippingActorHolder* mActorHolder; // 8
    al::ClippingGroupHolder* mGroupHolder; // C
    al::ViewGroupHolder* mViewGroupHolder; // 10
};
