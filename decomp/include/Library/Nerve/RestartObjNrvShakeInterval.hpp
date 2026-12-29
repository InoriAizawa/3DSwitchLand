#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The player still touches the flag; it only shakes again a few frames after that.
// 0x4 bytes, as far as is known
class RestartObjNrvShakeInterval : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00353180 v00

};
