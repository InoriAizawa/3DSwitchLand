#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class LayoutAppearWaitNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::LayoutAppearWaitNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035C2E8 v00

};
