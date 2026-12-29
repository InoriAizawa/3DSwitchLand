#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class SimpleLayoutAppearWaitEndNrvEnd; }

// 0x4 bytes, as far as is known
class al::SimpleLayoutAppearWaitEndNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00373650 v00

};
