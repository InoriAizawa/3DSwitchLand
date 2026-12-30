#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// BunbunAndPunpunTagObj plays the demo meanwhile.
// 0x4 bytes, as far as is known
class BunbunNrvDemo : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003472C0 v00

};
