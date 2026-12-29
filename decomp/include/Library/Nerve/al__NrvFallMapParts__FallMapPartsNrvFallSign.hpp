#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvFallSign; } }

// 0x4 bytes, as far as is known
class al::NrvFallMapParts::FallMapPartsNrvFallSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00357B6C v00

};
