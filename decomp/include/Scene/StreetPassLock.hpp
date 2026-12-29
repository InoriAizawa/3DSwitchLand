#pragma once

#include "Types.hpp"

// Locks the StreetPass message box as long as it exists.
// 0x1 bytes, as far as is known
class StreetPassLock
{
public:
    StreetPassLock(); // 001DCEE4
    ~StreetPassLock(); // 001DCF04
    bool isFailed(); // 00335288

    u8 mResult; // 0
};
