#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class BgmLineNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::BgmLineNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003506E4 v00

};
