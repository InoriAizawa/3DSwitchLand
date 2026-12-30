#pragma once

#include "Types.hpp"

namespace cfl { class Coordinate; }

// Which way the axes of the Miis' vertices point.
// 0x6 bytes, as far as is known
class cfl::Coordinate
{
public:
    bool mIsFlipY; // 0
    bool mIsFlipZ; // 1
    bool mIsFlipX; // 2
    u8 mIndexY; // 3
    u8 mIndexZ; // 4
    u8 mIndexX; // 5
};
