#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class Koopa;

// Bowser turns to the player and shoots a single fire.
// 0x18 bytes
class KoopaStateFirePlayer : public al::NerveStateBase
{
public:
    KoopaStateFirePlayer(Koopa* koopa); // 001A31E0
    virtual void appear(); // 001A301C v10
    void exeFire(); // 001A3074

    Koopa* mKoopa; // C
    s32 mFireCount; // 10
    bool mIsWaitFirst; // 14
    u8 unk15[0x3];
};
