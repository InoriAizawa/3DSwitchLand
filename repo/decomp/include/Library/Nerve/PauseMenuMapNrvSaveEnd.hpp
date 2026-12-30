#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PauseMenuMapNrvSaveEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00359EC0 v00

};
