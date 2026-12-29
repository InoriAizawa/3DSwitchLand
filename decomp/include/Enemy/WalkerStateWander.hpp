#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"

class WalkerStateParam;
class WalkerStateWanderParam;
class WalkerWanderArea;
namespace al { class LiveActor; }

// 0x20 bytes
class WalkerStateWander : public al::NerveStateBase
{
public:
    WalkerStateWander(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateWanderParam* wanderParam); // 0026B9D0
    virtual void appear(); // 00186258 v10
    void setWanderCenter(const sead::Vector3f& center); // 0026B6C4
    void exeWalk(); // 00186274

    al::LiveActor* mActor; // C
    sead::Vector3f* mFront; // 10
    WalkerWanderArea* mWanderArea; // 14
    WalkerStateParam* mParam; // 18
    WalkerStateWanderParam* mWanderParam; // 1C
};
