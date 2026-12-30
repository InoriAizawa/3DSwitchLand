#include "Library/Collision/TriangleFilterFunc.hpp"

#include "Player/Triangle.hpp"
#include "Types.hpp"

bool al::TriangleFilterFunc::isInvalidTriangle(const al::Triangle& triangle)
{
    return ((s32 (*)(s32, s32))mFunc)((s32)&triangle, (s32)&triangle);
}
