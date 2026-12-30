#pragma once

#include "Types.hpp"

namespace cfl { class AuthorID; }

// The console that a Mii was made on.
// 0x8 bytes, as far as is known
class cfl::AuthorID
{
public:
    u16 mValue[4]; // 0
};
