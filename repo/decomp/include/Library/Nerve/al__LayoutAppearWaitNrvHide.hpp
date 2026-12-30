#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class LayoutAppearWaitNrvHide; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::LayoutAppearWaitNrvHide : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035C2A0 v00

};
