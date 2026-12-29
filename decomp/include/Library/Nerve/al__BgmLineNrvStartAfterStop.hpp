#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class BgmLineNrvStartAfterStop; }
namespace al { class NerveKeeper; }

// Starts the next music once the last one has faded out.
// 0x4 bytes, as far as is known
class al::BgmLineNrvStartAfterStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003506E8 v00

};
