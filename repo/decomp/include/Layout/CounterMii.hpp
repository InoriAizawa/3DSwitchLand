#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class CounterMiiNrvWait;
class MysteryBoxData;
namespace al { class LayoutInitInfo; }

// 0x3c bytes
class CounterMii : public al::LayoutActor
{
public:
    CounterMii(al::LayoutInitInfo* info, MysteryBoxData* box, s32 starNum, bool isAssistBlockUnused); // 00180A68

    MysteryBoxData* mBox; // 30
    s32 mStarNum; // 34
    bool mIsAssistBlockUnused; // 38
    u8 unk39[0x3];
};

extern CounterMiiNrvWait sCounterMiiNrvWait;
