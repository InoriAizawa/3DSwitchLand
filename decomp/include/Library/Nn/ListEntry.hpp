#pragma once

#include "Types.hpp"

namespace nn { namespace ubl { class ListEntry; } }

// A blocked user, or an empty place if mKind is 7.
// 0xc bytes, as far as is known
class nn::ubl::ListEntry
{
public:
    s32 mIdLow; // 0
    s32 mIdHigh; // 4
    s32 mKind; // 8
};
