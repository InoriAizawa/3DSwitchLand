#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class BrosStateAppearNrvJumpEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BrosStateAppearNrvJump : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035E1D8 v00

};

extern BrosStateAppearNrvJumpEnd sBrosStateAppearNrvJumpEnd;
