#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ItemStateScaleNrvAppear;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ItemStateScaleNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036D87C v00

};

namespace al { f32 easeOutElastic(f32 rate, f32 start, f32 end, f32 amplitude, f32 frequency); } // 001E5620
