#pragma once

#include "Library/Cfl/CflCharInfo.hpp"
#include "Types.hpp"

namespace cfl { class HiddenEntry; }

// A Mii of the hidden database, in a list from the oldest (head) to the newest (tail).
// 0xe bytes, as far as is known
class cfl::HiddenEntry
{
public:
    cfl::CreateID mCreateID; // 0
    u16 mNext; // A
    u16 mPrev; // C
};
