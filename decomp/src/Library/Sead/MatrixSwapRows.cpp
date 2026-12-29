#include "Library/Nw/Matrix44f.hpp"
#include "Types.hpp"

void sead::Matrix44f::swapXYRows()
{
    f32 x1 = m[1];
    f32 x2 = m[2];
    f32 x3 = m[3];
    f32 y0 = m[4];
    f32 y1 = m[5];
    f32 y2 = m[6];
    f32 y3 = m[7];
    m[4] = m[0];
    m[5] = x1;
    m[6] = x2;
    m[7] = x3;
    m[0] = y0;
    m[1] = y1;
    m[2] = y2;
    m[3] = y3;
}
