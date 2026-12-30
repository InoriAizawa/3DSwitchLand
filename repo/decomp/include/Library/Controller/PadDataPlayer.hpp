#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class PadDataFrame; }
namespace al { class PadDataPlayer; }

// Plays recorded input: the title screen's demo.
// 0x14 bytes
class al::PadDataPlayer
{
public:
    PadDataPlayer(); // 001D1380
    virtual void readNext(al::PadDataFrame* out); // 001D1324 v00
    virtual bool isEnd(); // 00333C5C v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 getRestNum(); // 00333C50 v0C
    virtual void end(); // 001D4B50 v10
    void load(const char* name); // 001D1258

    al::PadDataFrame* mFrames; // 4
    s32 mIndex; // 8
    s32 mFrameNum; // C
    bool mIsEnd; // 10
    u8 unk11[0x3];
};
