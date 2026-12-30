#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WalkerStateFind;
class WalkerStateFindParam;
class WalkerStateParam;
namespace al { class LiveActor; }
namespace al { class Nerve; }

// 0x1c bytes
class WalkerStateFind : public al::NerveStateBase
{
public:
    WalkerStateFind(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateFindParam* findParam); // 001A1608
    virtual void appear(); // 001A15F4 v10

    al::LiveActor* mActor; // C
    sead::Vector3f* mFront; // 10
    WalkerStateParam* mParam; // 14
    WalkerStateFindParam* mFindParam; // 18
};

// 0x38 bytes, as far as is known
class WalkerStateFindParam
{
public:
    WalkerStateFindParam(); // 001B936C
    ~WalkerStateFindParam(); // 001B93C4

    s32 mFindTime; // 0
    f32 mJumpPower; // 4
    f32 mTurnSpeedDegree; // 8
    sead::FixedSafeString<32> mFindActionName; // C
};

extern al::Nerve sWalkerStateFindNrvFind;
