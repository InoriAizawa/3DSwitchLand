#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class TreeANrvJump;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TreeAPlayerBinderNrvHandStandJump : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364C08 v00

};

extern TreeANrvJump sTreeANrvJump;
