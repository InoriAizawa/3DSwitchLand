#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

namespace al { class NerveStateBase; }

// 0xc bytes
class al::NerveStateBase : public al::NerveExecutor
{
public:
    NerveStateBase(); // 002684D8
    virtual void init(); // 001E2D98 v0C
    virtual void appear(); // 001E2DA8 v10
    virtual void kill(); // 001E2D9C v14
    virtual bool update(); // 001E2DB4 v18
    virtual void control(); // 001E2DE8 v1C

    bool mIsDead; // 8
    u8 unk9[0x3];
};
