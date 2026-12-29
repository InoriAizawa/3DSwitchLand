#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class NokonokoNrvFall;
namespace al { class NerveKeeper; }

// The first ten frames off the edge; then it falls for good.
// 0x4 bytes, as far as is known
class NokonokoNrvFallStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034D344 v00

};

extern NokonokoNrvFall sNokonokoNrvFall;
