#pragma once

#include "Layout/FileInfo.hpp"
#include "Types.hpp"

namespace cfl { class StoreData; }
namespace sead { class RamReadStream; }
namespace sead { class Stream; }

// The present that waits in a Toad House, brought by a Mii met on StreetPass.
// 0x20 bytes, as far as is known
class KinopioHousePresentData
{
public:
    KinopioHousePresentData(); // 0016D1D4
    void clear(); // 0016D17C
    void read(sead::RamReadStream* stream); // 0016CF98
    void setPresent(cfl::StoreData* mii, s32 metCount, s32 metMiiIndex); // 0016D020
    void setEmpty(); // 0016D12C
    void setTaken(); // 0016D1C8
    bool hasPresent(); // 0027837C
    bool isRefillable(); // 00329944
    void refill(); // 0016D068
    void clearMii(); // 0016D0E0
    void write(sead::Stream* stream); // 0032990C

    bool mIsEmpty; // 0
    u8 unk1[0x7];
    sead::DateTime mTime; // 8
    cfl::StoreData* mMii; // 10
    u8 mMetCount; // 14
    bool mHasPresent; // 15
    bool mIsRefilled; // 16
    u8 unk17[0x1];
    s32 mMetMiiIndex; // 18
    bool mIsTaken; // 1C
    u8 unk1D[0x3];
};
