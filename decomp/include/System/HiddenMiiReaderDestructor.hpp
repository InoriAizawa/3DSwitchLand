#pragma once

#include "Types.hpp"

namespace cfl { class CreateID; }
namespace cfl { class HiddenMiiData; }
namespace cfl { class StoreData; }
namespace sead { class DateTime; }

// Reads the hidden Miis (those met on StreetPass) from the console's Mii database.
// 0xc bytes, as far as is known
class HiddenMiiReader
{
public:
    HiddenMiiReader(); // 001BE4D4
    ~HiddenMiiReader(); // 0023E8EC
    bool findMii(cfl::StoreData* mii, cfl::CreateID* id); // 001BE3F4
    s32 getNewMiis(cfl::HiddenMiiData* miis, s32 num, sead::DateTime* time, s32 isIgnoreFuture); // 001BE29C
    void placeKinopioHousePresents(); // 0016B6C0
    void open(); // 001BE27C

    void* mBuffer; // 0
    u32 mBufferSize; // 4
    bool mIsOpen; // 8
    u8 unk9[0x3];
};
