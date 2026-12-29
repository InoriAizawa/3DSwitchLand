#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class BrosMovePoint;
class BrosStateMoveParam;
namespace al { class ActorInitInfo; }
namespace al { class ActorStateParabolicMove; }
namespace al { class LiveActor; }

// Jumps to one of the places linked to the brother, in turn or to the one farthest from the player.
// 0x34 bytes
class BrosStateMove : public al::NerveStateBase
{
public:
    BrosStateMove(al::LiveActor* actor, const al::ActorInitInfo& info, al::LiveActor* weapon, sead::Vector3f* connectedTrans, bool isAdjustShadowLength, bool isConnected); // 001401F4
    virtual void appear(); // 0013FF7C v10
    virtual void kill(); // 0013FF54 v14
    void initPoints(const al::ActorInitInfo& info); // 0013FD64
    void selectFarthestPoint(); // 0013FE84

    al::LiveActor* mActor; // C
    BrosStateMoveParam* mParam; // 10
    sead::PtrArrayImpl mPoints; // 14
    BrosMovePoint** mCurrentPoint; // 20
    al::ActorStateParabolicMove* mParabola; // 24
    al::LiveActor* mWeapon; // 28
    sead::Vector3f* mConnectedTrans; // 2C
    bool mIsNoLinkedPoint; // 30
    bool mIsAdjustShadowLength; // 31
    bool mIsConnected; // 32
    u8 unk33[0x1];
};
