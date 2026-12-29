#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KinopioHouseSceneNrvStopPlay : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00365F0C v00

};
