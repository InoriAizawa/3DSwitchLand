#include "Library/Cfl/CflColor.hpp"

#include "Library/Cfl/MiiIcon.hpp"
#include "Types.hpp"

s32 cfl::getSkinColor(s32 index)
{
    if (index > 5) index = 5;
    return sCflSkinColors[index];
}
