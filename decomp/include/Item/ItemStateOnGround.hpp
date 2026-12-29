#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"

class ItemMoveParam;
class ItemStateOnGround;
class ItemStateOnGroundNrvLand;
namespace al { class CollisionParts; }
namespace al { class LiveActor; }
namespace al { class MtxConnector; }

// 0x34 bytes, as far as is known
class al::MtxConnector
{
public:
    MtxConnector(); // 00279220
    void multQT(sead::Quatf* quat, sead::Vector3f* trans); // 0032B9DC
    void multVec(sead::Vector3f* out, const sead::Vector3f& vec); // 0032BB40
    void multVec_0026F3A8(sead::Vector3f* out, const sead::Vector3f& pos); // 0026F3A8
    void init(sead::Matrix34f* parentMtx); // 00187A24
    void init(sead::Matrix34f* parentMtx, const sead::Matrix34f& baseMtx); // 00187A58

    sead::Matrix34f mBaseMtx; // 0
    sead::Matrix34f* mParentMtx; // 30
};

// An item that has landed: it stays where it is, or on the bone roller coaster it landed on.
// 0x28 bytes
class ItemStateOnGround : public al::NerveStateBase
{
public:
    ItemStateOnGround(al::LiveActor* actor, ItemMoveParam* param); // 0027FF74
    virtual void appear(); // 001413AC v10
    bool tryConnectRollerCoaster(); // 00141284

    al::LiveActor* mActor; // C
    ItemMoveParam* mMoveParam; // 10
    al::CollisionParts* mConnectedParts; // 14
    al::MtxConnector* mMtxConnector; // 18
    sead::Vector3f mConnectedTrans; // 1C
};

extern ItemStateOnGroundNrvLand sItemStateOnGroundNrvLand;
