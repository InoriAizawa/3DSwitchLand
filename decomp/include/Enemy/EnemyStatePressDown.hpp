#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyStatePressDown;
class EnemyStatePressDownNrvPressDown;
class EnemyStatePressDownParam;
struct S_C_003CF9EC_28;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003CF9EC_28
{
    u8 unk0[0x4];
};

// An enemy pressed down by the player's ground pound: stays below the player until both reach the ground.
// 0x2c bytes
class EnemyStatePressDown : public al::NerveStateBase
{
public:
    EnemyStatePressDown(al::LiveActor* actor, EnemyStatePressDownParam* param, const char* actionName); // 0027AF20
    virtual void appear(); // 0019C694 v10

    al::LiveActor* mActor; // C
    EnemyStatePressDownParam* mParam; // 10
    sead::Vector3f mDir; // 14
    const char* mActionName; // 20
    bool mIsOnGround; // 24
    u8 unk25[0x3];
    s32 mOnGroundStep; // 28
};

extern EnemyStatePressDownNrvPressDown sEnemyStatePressDownNrvPressDown;
extern EnemyStatePressDownParam sEnemyStatePressDownParamDefault;
