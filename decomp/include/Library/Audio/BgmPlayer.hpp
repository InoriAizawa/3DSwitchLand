#pragma once

#include "Item/ItemAppearPopUpAbove.hpp"
#include "Types.hpp"

namespace al { class BgmDirectorNrvPause; }
namespace al { class BgmPlayer; }

// 0x1c bytes
class al::BgmPlayer : public al::BgmPlayerBase
{
public:
    BgmPlayer(); // 0015C938
    virtual void update(); // 001BD364 v08
    bool startBgm(const char* bgmName); // 0025FA90
    void stop(s32 fadeFrames); // 00260440

};

void pauseBgm(s32 fadeFrames); // 001BD3C8
s32 func_001DE0AC(s32 a0); // 001DE0AC

extern al::BgmDirectorNrvPause sBgmDirectorNrvPause;
