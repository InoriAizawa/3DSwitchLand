#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WalkerStateAttack;
class WalkerStateAttackNrvEnd;
class WalkerStateAttackNrvLoop;
class WalkerStateAttackNrvStart;
class WalkerStateAttackNrvWait;
class WalkerStateAttackParam;
class WalkerStateParam;
namespace al { class LiveActor; }

// 0x1c bytes
class WalkerStateAttack : public al::NerveStateBase
{
public:
    WalkerStateAttack(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateAttackParam* attackParam); // 001861D8
    virtual void appear(); // 001861C4 v10

    al::LiveActor* mActor; // C
    sead::Vector3f* mFront; // 10
    WalkerStateParam* mParam; // 14
    WalkerStateAttackParam* mAttackParam; // 18
};

// 0x34 bytes, as far as is known
class WalkerStateAttackParam
{
public:
    WalkerStateAttackParam(); // 001A62EC
    ~WalkerStateAttackParam(); // 001A6338

    f32 mJumpPower; // 0
    s32 mEndStep; // 4
    sead::FixedSafeString<32> mEndActionName; // 8
};

extern WalkerStateAttackNrvStart sWalkerStateAttackNrvStart;
extern WalkerStateAttackNrvLoop sWalkerStateAttackNrvLoop;
extern WalkerStateAttackNrvEnd sWalkerStateAttackNrvEnd;
extern WalkerStateAttackNrvWait sWalkerStateAttackNrvWait;
