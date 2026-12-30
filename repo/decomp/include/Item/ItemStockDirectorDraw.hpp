#pragma once

#include "Types.hpp"

class ButtonItemStockNrvGet;
class ButtonItemStockNrvGetWait;
namespace al { class LiveActor; }

// 0x3c bytes, as far as is known
struct S_00158960_C
{
    u8 unk0[0x38];
    al::LiveActor* unk38; // 38
};

extern ButtonItemStockNrvGetWait sButtonItemStockNrvGetWait;
extern ButtonItemStockNrvGet sButtonItemStockNrvGet;
