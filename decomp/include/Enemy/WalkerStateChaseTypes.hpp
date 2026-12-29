#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class WalkerStateChaseParam;
class WalkerStateParam;
namespace al { class LiveActor; }

// The walker runs after the player until it loses sight of them.
// 0x24 bytes
class WalkerStateChase : public al::NerveStateBase
{
public:
    WalkerStateChase(al::LiveActor* actor, sead::Vector3f* front, WalkerStateParam* param, WalkerStateChaseParam* chaseParam, bool isEndWhenLost); // 00259360
    virtual void appear(); // 00177DF0 v10

    al::LiveActor* mActor; // C
    sead::Vector3f* mFront; // 10
    WalkerStateParam* mParam; // 14
    WalkerStateChaseParam* mChaseParam; // 18
    bool mIsEndWhenLost; // 1C
    u8 unk1D[0x3];
    s32 mLostStep; // 20
};
