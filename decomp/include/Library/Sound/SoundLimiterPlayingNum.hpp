#pragma once

#include "Library/Sound/SoundLimiter.hpp"
#include "Types.hpp"

struct S_001C232C;
struct S_001E2340;
struct S_001E2340_4;
namespace al { class SoundDirector; }
namespace al { class SoundLimiterPlayingNum; }

// 0x8 bytes, as far as is known
struct S_001E2340
{
    u8 unk0[0x4];
    S_001E2340_4* unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001E2340_4
{
    u8 unk0[0x4];
    S_001E2340_4* unk4; // 4
    S_001C232C* unk8; // 8
};

// Stops sounds of which more than LimitPlayingNum play.
// 0x4 bytes
class al::SoundLimiterPlayingNum : public al::SoundLimiter
{
public:
    SoundLimiterPlayingNum(); // 001E23E4
    virtual void doLimit(al::SoundDirector* director); // 001E2340 v0C

};
