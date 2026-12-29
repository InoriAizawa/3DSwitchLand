#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class WalkerStateFallNrvFall;
class WalkerStateFallNrvLand;
class WalkerStateParam;
namespace al { class LiveActor; }

// 0x14 bytes
class WalkerStateFall : public al::NerveStateBase
{
public:
    WalkerStateFall(al::LiveActor* actor, WalkerStateParam* param); // 001675D4
    virtual void appear(); // 00167598 v10

    al::LiveActor* mActor; // C
    WalkerStateParam* mParam; // 10
};

extern WalkerStateFallNrvFall sWalkerStateFallNrvFall;
extern WalkerStateFallNrvLand sWalkerStateFallNrvLand;
