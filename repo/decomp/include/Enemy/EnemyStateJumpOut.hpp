#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class EnemyStateJumpOutNrvEnd;
class EnemyStateJumpOutNrvLoop;
class EnemyStateJumpOutNrvStart;
namespace al { class LiveActor; }

// 0x14 bytes
class EnemyStateJumpOut : public al::NerveStateBase
{
public:
    EnemyStateJumpOut(al::LiveActor* actor, f32 gravityAccel); // 0018B5C4
    virtual void appear(); // 0018B5A4 v10

    al::LiveActor* mActor; // C
    f32 mGravityAccel; // 10
};

extern EnemyStateJumpOutNrvStart sEnemyStateJumpOutNrvStart;
extern EnemyStateJumpOutNrvLoop sEnemyStateJumpOutNrvLoop;
extern EnemyStateJumpOutNrvEnd sEnemyStateJumpOutNrvEnd;
