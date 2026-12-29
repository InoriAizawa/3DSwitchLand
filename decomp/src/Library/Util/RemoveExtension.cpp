#include "Library/Util/RemoveExtension.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/AudioKeeperSe.hpp"
#include "Types.hpp"

// Copies the path without the last dot and what follows it, unless the dot is part of a folder's name or starts the file's.
void al::removeExtensionString(const char* out, u32 size, const char* path)
{
    snprintf(out, size, "%s", path);
    const char* p = strrchr(out, 0x2E);
    const char* p2 = strrchr(out, 0x2F);
    if (p2 <= p && &p2[1] != p && p) *((char*)p) = 0;
}
