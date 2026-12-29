#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PlayerFireBallNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0015227C v00
    virtual const char* vf08(); // 0035D764 v08

};
