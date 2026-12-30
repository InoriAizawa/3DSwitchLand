#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class BgmLineNrvStartDelayed; }
namespace al { class NerveKeeper; }

// Starts the music once the given number of frames is over.
// 0x4 bytes, as far as is known
class al::BgmLineNrvStartDelayed : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003507BC v00

};
