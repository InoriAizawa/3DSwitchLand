#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class GameCountUp;
namespace al { class AudioKeeper; }
namespace al { class LayoutInitInfo; }

// 0x18 bytes
class CoinCharger : public al::NerveExecutor
{
public:
    CoinCharger(const al::LayoutInitInfo& info); // 0027A834
    bool isEnd(); // 00326808
    void start(const sead::Vector3f& trans, s32 coinNum, bool isFixed); // 00270458

    GameCountUp* mGameCountUp; // 8
    s32 mCoinNum; // C
    s32 mAddedCoinNum; // 10
    al::AudioKeeper* mAudioKeeper; // 14
};
