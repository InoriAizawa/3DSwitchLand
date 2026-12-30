#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class SimpleLayoutAppearWaitEndNrvAppear; }

// 0x4 bytes, as far as is known
class al::SimpleLayoutAppearWaitEndNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0037370C v00

};
