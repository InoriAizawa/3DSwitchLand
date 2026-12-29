#include "Library/Collision/TriangleNotFloor.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isNotFloorTriangle(const al::Triangle& triangle)
{
    sead::Vector3f downDir;
    f32 downX = -sead::Vector3f::ey.x;
    f32 downY = -flt((s32)data_004305D8);
    downDir.z = -data_004305DC;
    downDir.x = downX;
    downDir.y = downY;
    return al::isFloorPolygon(triangle.mNormals[0], downDir) ^ 1;
}

void func_002D3464()
{

}

void func_002D3468()
{

}
