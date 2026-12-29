#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvTogezo { class TogezoNrvSearch; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvTogezo::TogezoNrvSearch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00349B24 v00

};
