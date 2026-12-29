#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Types.hpp"

void al::ArchiveEntry::clear()
{
    al::FileLoadEntry::clear();
    mResource = NULL;
}
