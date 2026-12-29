#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class GeneratorBoxHopChildNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class GeneratorBoxHopChildNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B6F8 v00

};

extern GeneratorBoxHopChildNrvWait sGeneratorBoxHopChildNrvWait;
