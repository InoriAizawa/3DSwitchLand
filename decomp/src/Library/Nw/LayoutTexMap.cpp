#include "Library/Nw/LayoutTexMap.hpp"

#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Types.hpp"

bool nw::lyt::equalsMaterialName(const char* a, const char* b)
{
    s32 v = strncmp(a, b, 0x14);
    return 1 >= (u32)v ? 1 - v : 0;
}
