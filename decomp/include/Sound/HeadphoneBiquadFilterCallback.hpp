#pragma once

#include "Types.hpp"

class BiquadFilterCoefficients;
class HeadphoneBiquadFilterCallback;

// 0xc bytes, as far as is known
class BiquadFilterCoefficients
{
public:
    s32 unk0; // 0
    s32 unk4; // 4
    u16 unk8; // 8
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
class HeadphoneBiquadFilterCallback
{
public:
    virtual void vf00(); // 001B642C v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void getCoefficients(s32 type, BiquadFilterCoefficients* coefficients); // 0032E8FC v08

};
