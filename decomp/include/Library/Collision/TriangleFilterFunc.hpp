#pragma once


namespace al { class Triangle; }
namespace al { class TriangleFilterFunc; }

// Asks a function whether a triangle is to be left out.
// 0x8 bytes, as far as is known
class al::TriangleFilterFunc
{
public:
    virtual bool isInvalidTriangle(const al::Triangle& triangle); // 00334ED8 v00

    void* mFunc; // 4
};
