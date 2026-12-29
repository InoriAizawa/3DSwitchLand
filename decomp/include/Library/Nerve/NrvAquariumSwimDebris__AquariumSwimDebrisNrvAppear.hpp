#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvAquariumSwimDebris { class AquariumSwimDebrisNrvAppear; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvAquariumSwimDebris::AquariumSwimDebrisNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367EC0 v00

};
