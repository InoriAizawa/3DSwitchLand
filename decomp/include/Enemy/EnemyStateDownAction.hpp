#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

// Stands still, plays one action and ends with it.
// 0x10 bytes
class EnemyStateDownAction : public al::NerveStateBase
{
public:
    EnemyStateDownAction(al::LiveActor* actor); // 0025CEA4
    virtual void appear(); // 00184A64 v10
    virtual const char* getActionName() { return NULL; } // v20

    al::LiveActor* mActor; // C
};
