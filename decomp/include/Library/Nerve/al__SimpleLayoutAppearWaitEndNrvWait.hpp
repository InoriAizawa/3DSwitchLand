#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class SimpleLayoutAppearWaitEndNrvWait; }

// 0x4 bytes, as far as is known
class al::SimpleLayoutAppearWaitEndNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003736C4 v00

};
