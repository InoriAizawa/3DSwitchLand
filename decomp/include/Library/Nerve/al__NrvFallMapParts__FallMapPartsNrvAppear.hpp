#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvFallMapParts { class FallMapPartsNrvAppear; } }

// 0x4 bytes, as far as is known
class al::NrvFallMapParts::FallMapPartsNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00357B08 v00

};
