#include "Library/Collision/WallTriangleFilter.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Nothing to destroy: runs at exit for GamaguchiKun's parameters at 0042F510.
void func_002D515C()
{

}

// Filter for GyroLauncher::isPredictLanding's hit check.
bool isNotFloorTriangle(const al::Triangle& triangle)
{
    sead::Vector3f down;
    f32 downX = -sead::Vector3f::ey.x;
    f32 downY = -flt((s32)data_004305D8);
    down.z = -data_004305DC;
    down.x = downX;
    down.y = downY;
    return al::isFloorPolygon(triangle.mNormals[0], down) ^ 1;
}

// Nothing to destroy: runs at exit for the object at 003F73A8.
void func_002D51A4()
{

}
