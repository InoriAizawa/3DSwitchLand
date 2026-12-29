#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvWait; } }

// 0x4 bytes, as far as is known
class al::NrvFallMapParts::FallMapPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00357AD0 v00

};
