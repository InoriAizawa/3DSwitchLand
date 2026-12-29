#pragma once

#include "Types.hpp"

// Which of the 900 directory numbers are in use, one bit each.
// 0xe2 bytes, as far as is known
class PhotoDirectoryFlags
{
public:
    u8 mIsUsed[113]; // 0
    u8 mIsOwn[113]; // 71
};
