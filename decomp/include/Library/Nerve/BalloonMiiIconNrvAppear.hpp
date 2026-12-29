#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class BalloonMiiIconNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BalloonMiiIconNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034CFEC v00

};

extern BalloonMiiIconNrvWait sBalloonMiiIconNrvWait;
