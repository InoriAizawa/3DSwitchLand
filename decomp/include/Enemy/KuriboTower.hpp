#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KuriboTowerChild;
class KuriboTowerStack;
class RailPointList;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class HitSensor; }
namespace al { class LiveActorGroup; }
namespace al { class MtxConnector; }

// A tower of Goombas (up to ten).
// 0xa4 bytes
class KuriboTower : public al::LiveActor
{
public:
    KuriboTower(const sead::SafeString& name); // 0012F1FC
    virtual void init(const al::ActorInitInfo& info); // 0012EF84 v04
    virtual void initAfterPlacement(); // 0012ECE8 v08
    virtual void makeActorAppeared(); // 0012EB98 v10
    virtual void makeActorDead(); // 0012EB38 v18
    virtual void control(); // 00153950 v4C
    void stackChildren(); // 0012EBB0
    void removeChild(al::LiveActor* child); // 0026F160
    bool isHitWall(const sead::Vector3f& pos, const sead::Vector3f& offset, const sead::Vector3f& dir, f32 height, f32 back, f32 length); // 0012EDFC
    s32 updateMaxPressedNum(); // 0012EF08
    void startAttackAll(); // 0012EDBC
    void startInvincible(); // 0012EDF0
    s32 calcPressedNum(); // 002597F0
    bool isTop(al::LiveActor* child); // 0025985C
    bool isOnLowerChild(al::LiveActor* child); // 00259888
    bool isBottom(al::LiveActor* child); // 00259948
    s32 getStackIndex(al::LiveActor* child); // 0032685C
    bool isChildSensor(al::HitSensor* sensor); // 00326894
    f32 calcPressedHeight(al::LiveActor* child); // 0032691C
    bool isNotInvincible(); // 003269A4
    bool tryNextRailPoint(al::LiveActor* child, f32 distance); // 003269B8
    KuriboTowerChild* getTopChild(); // 003269E0
    al::LiveActor* getChild(s32 index); // 003269FC
    KuriboTowerChild* getBottomChild(); // 00259974
    KuriboTowerChild* getLowerChild(al::LiveActor* child); // 0025A28C
    bool isExistArea(); // 002597E0
    void reflectAtWall(al::LiveActor* child); // 00259400
    sead::Vector3f* getRailPoint(); // 00217F08

    al::LiveActorGroup* mChildGroup; // 60
    KuriboTowerStack* mStack; // 64
    s32 mChildNum; // 68
    s32 mInvincibleTimer; // 6C
    al::MtxConnector* mMtxConnector; // 70
    s32 unk74; // 74
    RailPointList* mRailPoints; // 78
    al::AreaObjGroup* mAreaGroup; // 7C
    al::AreaObj* mAreaObj; // 80
    sead::Vector3f mAreaTrans; // 84
    sead::Vector3f mNearestPos; // 90
    s32 mMaxPressedNum; // 9C
    bool mIsCheckWall; // A0
    u8 unkA1[0x3];
};
