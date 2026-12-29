#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class SimpleLayoutAppearWaitNrvAppear; }

// 0x4 bytes, as far as is known
class al::SimpleLayoutAppearWaitNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00372630 v00

};
