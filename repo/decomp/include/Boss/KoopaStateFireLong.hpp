#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class Koopa;

// 0x18 bytes
class KoopaStateFireLong : public al::NerveStateBase
{
public:
    KoopaStateFireLong(Koopa* koopa); // 00189DEC
    virtual void appear(); // 00189C84 v10
    void exeFire(); // 00189CAC

    Koopa* mKoopa; // C
    u8 unk10[0x4];
    u8 unk14; // 14
    u8 unk15[0x3];
};
