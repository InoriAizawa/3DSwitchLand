#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Until the stage switch lets it turn.
// 0x4 bytes, as far as is known
class RotateMapPartsNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035D990 v00
    virtual const char* getActionName(); // 0035D980 v08

};
