#pragma once

#include "Item/StockItem.hpp"
#include "Types.hpp"

struct S_00261D88;
namespace al { class IUseNerve; }

// 0xbc bytes, as far as is known
struct S_00261D88
{
    u8 unk0[0x68];
    s32 unk68; // 68
    u8 unk6C[0x4c];
    u8 unkB8; // B8
    u8 unkB9[0x2];
    s8 unkBB; // BB
};

namespace al { f32 calcNerveJumpRate(al::IUseNerve* user, s32 step); } // 00261D88
namespace al { f32 easeByRate(f32 rate); } // 00261D98
namespace rp { const char* getStockItemModelName(StockItem item); } // 00261DC8
