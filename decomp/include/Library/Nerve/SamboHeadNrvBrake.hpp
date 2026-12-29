#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class SamboHeadNrvTurnWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SamboHeadNrvBrake : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F4F0 v00

};

extern SamboHeadNrvTurnWait sSamboHeadNrvTurnWait;
