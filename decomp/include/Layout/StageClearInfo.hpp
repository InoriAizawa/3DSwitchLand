#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

class WipeCurtain;
namespace al { class LayoutActor; }
namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppear; }
namespace al { class WipeSimple; }

// After a course: counts the time that is left down into coins, one for every ten, over the closed curtain.
// 0x30 bytes
class StageClearInfo : public al::NerveExecutor
{
public:
    StageClearInfo(const al::LayoutInitInfo& info); // 0018CC30
    void reset(); // 0018C9E4
    void end(); // 0018C9D8
    s32 setTimeLeft(s32 timeLeft, s32 playerLeftNum); // 0018C78C
    void start(); // 0018CA50
    void exeAppear(); // 0018CA9C
    bool countTime(); // 0018C7D4
    bool isCountEnd(); // 00251C7C

    WipeCurtain* mWipeCurtain; // 8
    al::WipeSimple* mWipeCurtainLower; // C
    al::LayoutActor* mCoinCounter; // 10
    al::LayoutActor* mTimeCounter; // 14
    al::SimpleLayoutAppear* mOneUpText; // 18
    s32 mTimeLeft; // 1C
    s32 mClearTime; // 20
    s32 mCoinCountStep; // 24
    bool mIsBestTime; // 28
    u8 unk29[0x3];
    s32 mPlayerLeftNum; // 2C
};
