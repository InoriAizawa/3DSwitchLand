#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyStateBlowDownParam;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// The enemy flies off, away from what hit it, and is gone after some frames.
// 0x28 bytes
class EnemyStateBlowDown : public al::NerveStateBase
{
public:
    EnemyStateBlowDown(al::LiveActor* actor, EnemyStateBlowDownParam* param, const char* actionName, bool isStrong); // 0027B544
    virtual void appear(); // 00189110 v10
    void setBlowDirFromSensor(al::HitSensor* sensor); // 0027B110
    void faceToAttacker(const sead::Vector3f& attackerTrans); // 001890B4

    al::LiveActor* mActor; // C
    EnemyStateBlowDownParam* mParam; // 10
    sead::Vector3f mBlowDir; // 14
    const char* mActionName; // 20
    u32 mMsg; // 24
};
