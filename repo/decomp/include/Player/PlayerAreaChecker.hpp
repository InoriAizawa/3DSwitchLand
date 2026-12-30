#pragma once

#include "Math/Vector.hpp"

// Tells in which kinds of areas a position is: death, water and waterfall.
// 0x4 bytes
class PlayerAreaChecker
{
public:
    PlayerAreaChecker(); // 00181D88
    virtual bool isInDeathArea(const sead::Vector3f& position); // 0026D25C v00
    virtual bool isInWater(const sead::Vector3f& position); // 0027F10C v04
    virtual bool isInWaterFall(const sead::Vector3f& position); // 0032B694 v08

};
