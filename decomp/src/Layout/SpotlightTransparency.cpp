#include "Layout/Spotlight.hpp"
#include "Types.hpp"

void Spotlight::setTransparency(s32 percent)
{
    mTransparency = (f32)percent * 0.01f;
}
