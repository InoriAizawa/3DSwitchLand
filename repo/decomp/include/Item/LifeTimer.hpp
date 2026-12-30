#pragma once

#include "Types.hpp"

namespace al { class LiveActor; }

// This is LifeTimer, with its table.
// 0x18 bytes
class LifeTimer
{
public:
    LifeTimer(al::LiveActor* actor, bool isBlink, bool isSound); // 00270EF8
    virtual void update(); // 001BFE58 v00
    void start(s32 time); // 00270FA0
    void end(); // 001BFDAC
    bool isBlinkStep(); // 0033005C

    al::LiveActor* mActor; // 4
    bool mIsBlink; // 8
    bool mIsEnd; // 9
    bool mIsSteadyBlink; // A
    u8 unkB[0x1];
    s32 mTime; // C
    s32 mBlinkStartTime; // 10
    bool mIsVisible; // 14
    bool mIsSound; // 15
    u8 unk16[0x2];
};
