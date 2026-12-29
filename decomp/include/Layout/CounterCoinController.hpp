#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Types.hpp"

class CounterCoin;
class CounterCoinController;
struct S_0018C720_0;

// 0x8 bytes, as far as is known
struct S_0018C720_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Shows the coin counter while the player stands still and for two seconds after a coin.
// 0xc bytes
class CounterCoinController : public al::NerveExecutor
{
public:
    CounterCoinController(CounterCoin* counterCoin); // 0018C720
    void endHide(); // 0018C668
    void hide(); // 0018C6A8
    void forceShow(); // 0018C6D8
    void endForceShow(); // 0018C674

    CounterCoin* mCounterCoin; // 8
};
