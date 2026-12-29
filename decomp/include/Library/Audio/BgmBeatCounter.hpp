#pragma once

#include "Types.hpp"

namespace al { class BgmBeatCounter; }
namespace al { class BgmPlayParam; }

// Tells when a tune reaches a beat, from the sample that plays.
// 0x10 bytes
class al::BgmBeatCounter
{
public:
    virtual void vf00() {}
    BgmBeatCounter(al::BgmPlayParam** playParam); // 001D400C
    void update(s32 sample); // 001D3F50
    s32 calcBeatNum(bool isHurryUp, s32 beat); // 001D3F5C

    s32 mSample; // 4
    s32 mPrevSample; // 8
    al::BgmPlayParam** mPlayParam; // C
};
