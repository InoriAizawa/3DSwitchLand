#pragma once

#include "Types.hpp"

namespace sead { class Matrix22f; }

// 0x10 bytes, as far as is known
class sead::Matrix22f
{
public:
    void setMultiply(const sead::Matrix22f& a, const sead::Matrix22f& b); // 0027C200

    f32 m[4]; // 0
};
