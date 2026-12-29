#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class LayoutAppearWaitNrvEnd; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::LayoutAppearWaitNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035C22C v00

};
