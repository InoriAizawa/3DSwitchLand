#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvFugumannen { class FugumannenNrvBlowDown; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvFugumannen::FugumannenNrvBlowDown : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00351134 v00

};
