#pragma once

#include "Types.hpp"

enum CollisionLocation : u8
{
    cCollisionLocation_None = 0,
    cCollisionLocation_Face = 1,
    cCollisionLocation_Edge1 = 2,
    cCollisionLocation_Edge2 = 3,
    cCollisionLocation_Edge3 = 4,
    cCollisionLocation_Corner1 = 5,
    cCollisionLocation_Corner2 = 6,
    cCollisionLocation_Corner3 = 7,
};
