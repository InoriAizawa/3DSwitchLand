#pragma once

#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Types.hpp"

namespace cfl { class StoreData; }

// A Mii that lies outside of the console's database, such as in a save.
// 0x60 bytes, as far as is known
class cfl::StoreData : public cfl::MiiDataOfficial
{
public:
    u8 unk5C[0x2];
    u16 mCrc; // 5E
};
