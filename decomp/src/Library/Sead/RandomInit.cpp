#include "Library/Sead/RandomInit.hpp"

#include "System/Random.hpp"
#include "Types.hpp"

// This is sead::Random::init(u32 seed), which the header declares.
void initRandom(sead::Random* random, u32 seed)
{
    s32 newX = (s32)((seed ^ seed >> 0x1E) * 0x6C078965) + 1;
    s32 newY = (s32)((newX ^ (u32)newX >> 0x1E) * 0x6C078965) + 2;
    random->mX = newX;
    random->mY = newY;
    s32 newZ = (s32)((newY ^ (u32)newY >> 0x1E) * 0x6C078965) + 3;
    random->mZ = newZ;
    random->mW = (s32)((newZ ^ (u32)newZ >> 0x1E) * 0x6C078965) + 4;
}
