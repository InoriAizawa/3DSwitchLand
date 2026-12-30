#pragma once

#include "Types.hpp"

namespace sead { class Matrix33f; }

// 0x24 bytes, as far as is known
class sead::Matrix33f
{
public:
    void setInverse(const sead::Matrix33f& matrix); // 0027C234
    void setInverseTranspose(const sead::Matrix33f& matrix); // 0027C338
    void setMultiply(const sead::Matrix33f& a, const sead::Matrix33f& b); // 0027C434
    void setTranspose(const sead::Matrix33f& matrix); // 0027C4DC
    void makeZero(); // 0027C508

    f32 m[9]; // 0
};
