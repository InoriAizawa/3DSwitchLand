#pragma once

#include "Types.hpp"

class CoinCollectNrvAppearFromEnemy;
class CoinCollectNrvMove;
class CoinCollectNrvWait;
class CounterCollectCoinNrvFlash;
struct S_0012AB6C_0;
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_0012AB6C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

namespace rp { void appearCoinCollectFromEnemy(al::LiveActor* actor); } // 0012AB30
namespace rp { void setGotCollectCoin(s32 index); } // 00176C3C
namespace rp { void startCollectCoinGet(s32 index); } // 00187A90
namespace rp { void getCollectCoin(s32 index); } // 002CCC88
namespace rp { void replaceTextChar(al::LayoutActor* layout, const char* paneName, s32 index, bool isGot); } // 002CEE50

extern CoinCollectNrvWait sCoinCollectNrvWait;
extern CoinCollectNrvMove sCoinCollectNrvMove;
extern CoinCollectNrvAppearFromEnemy sCoinCollectNrvAppearFromEnemy;
extern CounterCollectCoinNrvFlash sCounterCollectCoinNrvFlash;
